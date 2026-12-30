#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Rebuild the original 2.1.3 release from editable sources. No network or installer."""
import argparse
from hashlib import sha256
import importlib.util
import io
import json
from pathlib import Path
import sys
import zipfile
import zlib

ROOT = Path(__file__).resolve().parent
SOURCE = ROOT / "src"
MOD = "wop.fc.zip"
ADAPTER = "wop.fc.adapter.zip"
POLICY = "scripts/policy_common.das"
ROSTER = "backend/task_actor_roster.py"
VERSION = "2.1.3"
BUILD = "2.63.0.32-9501ac2dfa2269b3"
COMBAT = "scripts/offline/combat.nut"


def check(ok, message):
    if not ok:
        raise ValueError(message)


def hash_of(blob):
    return None if blob is None else sha256(blob).hexdigest()


def encode(obj):
    return (json.dumps(obj, ensure_ascii=False, indent=2) + "\n").encode("utf-8")


def read_src(name):
    p = (SOURCE / name).resolve(strict=True)
    check(SOURCE in p.parents and p.is_file(), "Invalid source path")
    return p.read_bytes()


def get_json(name):
    return json.loads(read_src(name))


def expand(rule):
    """Each edit addresses the original member in UTF-8 bytes. Whitespace matters."""
    result = []
    prev = 0
    for i, j, part in rule["edits"]:
        check(type(i) is int and type(j) is int and prev <= i <= j, "Bad edit range")
        if isinstance(part, dict):
            check(set(part) == {"source"} and type(part["source"]) is list, "Bad source list")
            part = "".join(read_src(f).decode("utf-8") for f in part["source"])
        check(isinstance(part, str), "Expected replacement text")
        result.append([i, j, part])
        prev = j
    return {"before": rule["before"], "after": rule["after"], "edits": result}


def projection(table, common=None):
    out = {}
    for category in ("game", "gui"):
        out[category] = {}
        for key, rule in table[category].items():
            shared = rule == {"shared": True}
            check(not shared or common is not None, "Missing common rule")
            out[category][key] = common[category][key] if shared else expand(rule)
    return out


def project(raw, rule):
    check(hash_of(raw) == rule["before"], "Upstream bytes do not match")
    raw = raw or b""
    pieces = []
    start = 0
    for i, j, replacement in rule["edits"]:
        check(start <= i <= j <= len(raw), "Edit outside member")
        pieces.extend((raw[start:i], replacement.encode("utf-8")))
        start = j
    pieces.append(raw[start:])
    value = b"".join(pieces)
    check(hash_of(value) == rule["after"], "Projected member differs")
    return value


def bundle(files):
    buf = io.BytesIO()
    with zipfile.ZipFile(buf, "w") as archive:
        for name, payload in sorted(files.items()):
            info = zipfile.ZipInfo(name, (2026, 1, 1, 0, 0, 0))
            info.create_system = 3
            info.external_attr = 0o100644 << 16
            archive.writestr(info, payload, compress_type=zipfile.ZIP_DEFLATED, compresslevel=9)
    return buf.getvalue()


def verify_stock(root, pins, profiles, roster):
    """Optional, read-only verification against the user's isolated original build."""
    root = root.resolve(strict=True)
    check(sys.flags.isolated and sys.flags.dont_write_bytecode, "Use python -I -B for --stock")
    reader = root / "tools/wtvromfs.py"
    check(hash_of(reader.read_bytes()) == pins["stock"]["tools/wtvromfs.py"], "Reader mismatch")
    spec = importlib.util.spec_from_file_location("wtvromfs", reader)
    vr = importlib.util.module_from_spec(spec)
    sys.modules["wtvromfs"] = vr
    spec.loader.exec_module(vr)
    checked = 0
    for group in ("game", "gui"):
        relative = f"client/{group}.vromfs.bin"
        source = root / relative
        check(hash_of(source.read_bytes()) == pins["stock"][relative], "Archive mismatch " + group)
        archive = vr.load_archive(source)
        check(not archive.warnings and not vr.checksum_problems(archive), "Invalid " + group)
        members = {e.name: e for e in archive.inner.entries}
        for rules in profiles:
            for member, rule in rules[group].items():
                entry = members.get(member.encode("utf-8"))
                raw = None if entry is None else archive.inner_bytes[entry.offset:entry.offset + entry.size]
                project(raw, rule)
                checked += 1
        del archive
    result = project((root / ROSTER).read_bytes(), roster[ROSTER])
    compile(result, ROSTER, "exec")
    print(f"Verified {checked} member rules and the roster on isolated stock inputs.")


def build(stock=None, preimage=None):
    expected = json.loads((ROOT / "expected.json").read_bytes())
    manifest = get_json("mod.json")
    adapter = get_json("adapter.json")
    pins = get_json("host/pins.json")
    table = get_json("combined.json")
    index = get_json("artifacts.json")
    for item in (manifest, adapter, pins, table, index):
        check(item["version"] == VERSION, "Wrong version")
    for item in (adapter, pins, index):
        check(item["buildId"] == BUILD, "Wrong OpenWT build")
    data = {"version": VERSION, "policy": table["policy"], **projection(table)}
    fire = projection(get_json("host/fire.json"), data)
    command = projection(get_json("host/command.json"), data)
    scout = expand(get_json("host/scout.json"))
    roster = {ROSTER: expand(get_json("backend/roster.json")[ROSTER])}
    check(roster[ROSTER]["after"] == expected["roster"], "Roster mismatch")
    template = read_src("host/bridge.py.in").decode("utf-8")
    for name, rule in (("FIRE", fire), ("COMMAND", command), ("SCOUT", scout)):
        marker = "@@" + name + "@@"
        check(template.count(marker) == 1, "Invalid bridge template")
        template = template.replace(marker, repr(rule))
    check(template.count("DATA = None") == 1, "Invalid data placeholder")
    body = template.replace("DATA = None", "DATA = " + repr(data)).encode("utf-8")
    check(hash_of(body) == adapter["helperSha256"] == pins["helper"] == expected["helper"], "Helper mismatch")
    compile(body, "bridge.py", "exec")
    policy = read_src(POLICY)
    check(hash_of(policy) == data["policy"]["sha256"] == adapter["policySha256"], "Fire control mismatch")
    payload = encode(data)
    check(hash_of(payload) == adapter["payloadSha256"], "Session data mismatch")
    mod = bundle({"mod.json": encode(manifest), POLICY: policy})
    check(hash_of(mod) == adapter["modSha256"], "Main ZIP mismatch. Check Python and zlib versions.")
    paired = bundle({"adapter.json": encode(adapter), "session-patches.json": payload})
    check(pins["artifacts"] == {MOD: hash_of(mod), ADAPTER: hash_of(paired)}, "Pinned archives differ")
    files = {
        "delivery/" + MOD: mod, "delivery/" + ADAPTER: paired,
        "delivery/roster.delta.json": encode(roster), "delivery/artifacts.json": encode(index),
        "pair/bridge.py": template.encode("utf-8"), "pair/pins.json": encode(pins),
    }
    check({n: hash_of(b) for n, b in files.items()} == expected["files"], "Build output mismatch")
    if stock is not None:
        verify_stock(stock, pins, (data, fire, command), roster)
    if preimage is not None:
        project(preimage.read_bytes(), scout)
        print("Verified the optional prior projection of " + COMBAT)
    return files


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", type=Path, help="Create a new output folder. Default checks in memory.")
    parser.add_argument("--stock", type=Path, help="Optional clean, isolated OpenWT 1.0.2 root")
    parser.add_argument("--combat-pre", type=Path, help="Optional combat.nut immediately before the AI layer")
    args = parser.parse_args()
    print("Python", sys.version.split()[0], "zlib", zlib.ZLIB_RUNTIME_VERSION)
    results = build(args.stock, args.combat_pre)
    if args.out is not None:
        args.out.mkdir(parents=True, exist_ok=False)
        for relative, blob in results.items():
            target = args.out / relative
            target.parent.mkdir(exist_ok=True)
            with target.open("xb") as dst:
                dst.write(blob)
    for path, blob in results.items():
        print(hash_of(blob), path)


if __name__ == "__main__":
    main()
