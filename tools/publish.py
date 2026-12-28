#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Create a complete, unsigned GroundCrew author release in a fresh local directory."""
import argparse
import hashlib
import ipaddress
import json
import os
from pathlib import Path, PureWindowsPath
import re
import shutil
import stat
import sys
import tempfile
import unicodedata
from urllib.parse import urlsplit, unquote
import zipfile

INDEX = "groundcrew-mods.json"
INDEX_V2 = "groundcrew-mods-v2.json"
BIDI = re.compile(r"[\u061c\u200e\u200f\u202a-\u202e\u2066-\u2069]")
PRODUCT = "OpenWT-GroundCrew-Mods"
MAX_FILE = 134217728
MAX_INDEX = 262144
FIRE = "wop.fc"
DEVICE = re.compile(r"(con|prn|aux|nul|com[0-9¹²³]|lpt[0-9¹²³])(?:\.|$)", re.I)


def require(ok, message):
    if not ok:
        raise ValueError(message)


def unique(pairs):
    result = {}
    for k, v in pairs:
        require(k not in result, f"JSON 字段重复：{k}")
        result[k] = v
    return result


def invalid_constant(value):
    raise ValueError(f"JSON 常量无效：{value}")


def document(raw):
    doc = json.loads(raw.decode("utf-8-sig"), object_pairs_hook=unique,
                     parse_constant=invalid_constant)
    require(isinstance(doc, dict), "JSON 顶层必须是对象")
    return doc


def fields(data, required, optional=()):
    require(isinstance(data, dict), "需要 JSON 对象")
    missing = set(required) - data.keys()
    extra = data.keys() - set(required) - set(optional)
    require(not missing, "缺少字段 " + ", ".join(sorted(missing)))
    require(not extra, "不支持字段 " + ", ".join(sorted(extra)))


def text(value, label, limit, multiline=False):
    require(isinstance(value, str), f"{label} 必须为字符串")
    require(multiline or value.strip(), f"{label} 不能为空")
    require(len(value.encode("utf-16-le")) <= 2 * limit, f"{label} 超过 {limit} 字符")
    require(all(unicodedata.category(c) != "Cc" or (multiline and c in "\r\n\t")
                for c in value), f"{label} 含控制字符")
    return value


def repository(value):
    require(isinstance(value, str), "repository 应为 owner/repo")
    prefix = "https://github.com/"
    if value.startswith(prefix):
        value = value[len(prefix):].removesuffix("/")
    require(re.fullmatch(r"[A-Za-z0-9](?:[A-Za-z0-9-]{0,37}[A-Za-z0-9])?/[A-Za-z0-9._-]{1,100}", value)
            and value.split("/")[1] not in (".", "..") and not value.lower().endswith(".git"),
            "repository 应为 owner/repo 或公开 GitHub 仓库首页 URL")
    return value


def public_url(value, label):
    value = text(value, label, 2048)
    decoded = unquote(value)
    if label == "authorUrl":
        require(not BIDI.search(decoded) and "\\" not in decoded,
                "authorUrl 不能含双向控制字符或反斜杠")
    require(not any(c.isspace() or c == "\\" for c in value)
            and not any(unicodedata.category(c) == "Cc" for c in decoded),
            f"{label} 含空白、反斜线或控制字符")
    parts = urlsplit(value)
    require(parts.scheme == "https" and parts.hostname and parts.port in (None, 443)
            and not any(c in parts.netloc for c in "@%[]")
            and not parts.netloc.endswith(":"),
            f"{label} 只允许 HTTPS 公共域名和默认 443 端口，不得含凭据或 IP")
    host = parts.hostname.encode("idna").decode("ascii").lower().removesuffix(".")
    try:
        ipaddress.ip_address(host)
    except ValueError:
        pass
    else:
        raise ValueError(f"{label} 不能使用 IP")
    labels = host.split(".")
    require(len(labels) >= 2 and len(host) <= 253
            and all(re.fullmatch(r"[a-z0-9](?:[a-z0-9-]{0,61}[a-z0-9])?", p) for p in labels)
            and re.fullmatch(r"[a-z]{2,63}|xn--[a-z0-9-]+", labels[-1])
            and labels[-1] not in ("localhost", "local", "internal", "lan", "home", "localdomain",
                                   "test", "example", "invalid", "onion")
            and not host.endswith(".home.arpa") and not host.startswith("localhost."),
            f"{label} 必须使用公共 DNS 域名")
    return value


def metadata(plan, manifest):
    tags = plan.get("tags", [])
    require(isinstance(tags, list) and len(tags) <= 12, "tags 必须是最多 12 项的数组")
    tags = [text(t, "标签", 24).strip() for t in tags]
    require(len(tags) == len({t.casefold() for t in tags}), "标签重复")
    mirrors = plan.get("mirrors", [])
    require(isinstance(mirrors, list) and len(mirrors) <= 6, "mirrors 必须是最多 6 项的数组")
    links = []
    for item in mirrors:
        fields(item, ("provider", "url"))
        links.append(dict(provider=text(item["provider"], "网盘名", 40).strip(),
                          url=public_url(item["url"], "网盘地址")))
    mod_id = manifest.get("id")
    version = manifest.get("version")
    require(type(manifest.get("apiVersion")) is int and manifest["apiVersion"] == 2,
            "只支持 API 2 原生模组")
    require(isinstance(mod_id, str) and 2 <= len(mod_id) <= 128
            and re.fullmatch(r"(?!core(?:\.|$))[a-z][a-z0-9_]*(?:\.[a-z0-9_]+)*", mod_id)
            and not DEVICE.match(mod_id), "mod.json 的 id 无效")
    require(isinstance(version, str) and re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+", version),
            "mod.json 的 version 必须是三段数字")
    return dict(id=mod_id, name=text(plan.get("name", manifest.get("name", mod_id)), "name", 96),
                author=text(plan["author"], "author", 96), version=version, apiVersion=2,
                buildId=text(plan["buildId"], "buildId", 128),
                description=text(plan.get("description", manifest.get("description", "")),
                                 "description", 2000, True),
                tags=tags, files=[], mirrors=links)


def copy_input(base, relative, target):
    require(isinstance(relative, str) and relative and not PureWindowsPath(relative).anchor
            and not Path(relative).is_absolute() and ":" not in relative,
            "ZIP 必须使用相对计划文件的本地路径")
    src = base / relative
    require(src.is_file() and not src.is_symlink(), "ZIP 文件不存在或为链接")
    size = 0
    digest = hashlib.sha256()
    with src.open("rb") as source, target.open("xb") as out:
        require(0 < os.fstat(source.fileno()).st_size <= MAX_FILE, "ZIP 大小须在 1 到 134217728 字节之间")
        while block := source.read(1024 * 1024):
            size += len(block)
            require(size <= MAX_FILE, "ZIP 超过 128 MiB")
            out.write(block)
            digest.update(block)
    return size, digest.hexdigest()


def inspect_zip(path, needed):
    with path.open("rb") as raw:
        require(raw.read(4) == b"PK\x03\x04", "需要普通 ZIP，不能是自解压程序")
    with zipfile.ZipFile(path) as archive:
        names = set()
        for info in archive.infolist():
            name = info.filename.removesuffix("/")
            parts = name.split("/")
            require(info.orig_filename == info.filename and not info.flag_bits & 1
                    and not stat.S_ISLNK(info.external_attr >> 16)
                    and not re.search(r'[\\:*?"<>|\x00-\x1f]', name)
                    and all(p and not p.endswith((" ", ".")) and not DEVICE.match(p) for p in parts)
                    and name.casefold() not in names, "ZIP 包含加密、重复或不安全的条目")
            names.add(name.casefold())
        for member in needed:
            require(member in archive.namelist(), f"ZIP 根目录缺少 {member}")
        require(archive.testzip() is None, "ZIP 完整性检查失败")
        data = {}
        for member in needed:
            info = archive.getinfo(member)
            require(0 < info.file_size <= MAX_FILE, f"{member} 大小无效")
            data[member] = archive.read(info)
        return data


def sha(data):
    return hashlib.sha256(data).hexdigest()


def validate_pair(mod, adapter, row):
    policy = "scripts/policy_common.das"
    with zipfile.ZipFile(mod) as z:
        require(policy in z.namelist() and 0 < z.getinfo(policy).file_size <= MAX_FILE,
                "火控 ZIP 缺少策略脚本")
        policy_sha = sha(z.read(policy))
    files = inspect_zip(adapter, ("adapter.json", "session-patches.json"))
    meta = document(files["adapter.json"])
    payload = files["session-patches.json"]
    patch = document(payload)
    require(meta.get("schema") == 1 and meta.get("kind") == "groundcrew.session-adapter"
            and meta.get("id") == FIRE and meta.get("version") == row["version"] == patch.get("version")
            and meta.get("buildId") == row["buildId"], "火控适配包 ID、版本或适用构建不匹配")
    require(meta.get("modSha256") == row["files"][0]["sha256"]
            and meta.get("payload") == "session-patches.json"
            and meta.get("payloadSha256") == sha(payload) and meta.get("policySha256") == policy_sha
            and isinstance(patch.get("policy"), dict) and patch["policy"].get("sha256") == policy_sha,
            "火控适配包与模组、策略或补丁内容不匹配")


def collect(base, item, dest, ids):
    fields(item, ("zip", "author", "buildId"), ("adapter", "tags", "mirrors", "name", "description", "authorUrl"))
    temp = dest / ".incoming"
    size, checksum = copy_input(base, item["zip"], temp)
    manifest = document(inspect_zip(temp, ("mod.json",))["mod.json"])
    row = metadata(item, manifest)
    key = row["id"]
    require(key not in ids, "模组 ID 重复：" + key)
    ids.add(key)
    require((key == FIRE) == ("adapter" in item), "只有 wop.fc 必须且可以填写 adapter")
    mod = dest / (key + ".zip")
    require(not mod.exists(), "发布附件文件名冲突：" + mod.name)
    temp.rename(mod)
    row["files"].append(dict(role="mod", file=mod.name, size=size, sha256=checksum))
    if key == FIRE:
        adapter = dest / (key + ".adapter.zip")
        require(not adapter.exists(), "发布附件文件名冲突：" + adapter.name)
        size, checksum = copy_input(base, item["adapter"], adapter)
        validate_pair(mod, adapter, row)
        row["files"].append(dict(role="adapter", file=adapter.name, size=size, sha256=checksum))
    return row


def write_index(path, schema, repo, rows):
    raw = json.dumps(dict(schema=schema, product=PRODUCT, repository=repo, mods=rows),
                     ensure_ascii=False, separators=(",", ":"), allow_nan=False).encode("utf-8")
    require(len(raw) <= MAX_INDEX, f"{path.name} 超过 256 KiB")
    path.write_bytes(raw)


def publish(plan, out):
    require(not os.path.lexists(out), "--out 必须是尚不存在的新目录")
    spec = document(plan.read_bytes())
    fields(spec, ("repository", "mods"))
    repo = repository(spec["repository"])
    mods = spec["mods"]
    require(isinstance(mods, list) and 1 <= len(mods) <= 128, "mods 必须包含 1 到 128 个条目")
    out.parent.mkdir(parents=True, exist_ok=True)
    work = Path(tempfile.mkdtemp(prefix=".groundcrew-", dir=out.parent))
    try:
        rows, ids, profiles = [], set(), {}
        for n, item in enumerate(mods, 1):
            try:
                row = collect(plan.parent, item, work, ids)
                if "authorUrl" in item:
                    profiles[row["id"]] = public_url(item["authorUrl"], "authorUrl")
                rows.append(row)
            except (OSError, ValueError, RuntimeError, zipfile.BadZipFile, EOFError) as exc:
                raise ValueError(f"第 {n} 个 Mod 校验失败：{exc}") from exc
        # Keep v1 rows untouched. V2 references the same files in this snapshot.
        write_index(work / INDEX, 1, repo, rows)
        if profiles:
            extended = [dict(row, authorUrl=profiles[row["id"]]) if row["id"] in profiles
                        else row for row in rows]
            write_index(work / INDEX_V2, 2, repo, extended)
        require(not os.path.lexists(out), "目标目录已存在")
        work.rename(out)
    finally:
        if work.exists():
            shutil.rmtree(work)
    return len(rows), sum(len(r["files"]) for r in rows)


def main():
    parser = argparse.ArgumentParser(description="离线生成地勤站第三方 Mod 完整发布目录")
    parser.add_argument("--plan", type=Path, required=True, help="作者计划 JSON")
    parser.add_argument("--out", type=Path, required=True, help="尚不存在的新目录")
    args = parser.parse_args()
    try:
        count, packages = publish(args.plan, args.out)
    except Exception as exc:
        print(f"生成失败：{exc}", file=sys.stderr)
        return 1
    indexes = INDEX + (f"、{INDEX_V2}" if (args.out / INDEX_V2).is_file() else "")
    print(f"已生成 {count} 个 Mod、{packages} 个 ZIP 和 {indexes}。未上传或签名。")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
