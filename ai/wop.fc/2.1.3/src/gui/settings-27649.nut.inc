function onGaiFire(handler) {
  if (!handler.isValid() || !checkObj(handler.scene) || handler.isFillingSettings)
    return
  let side = gaiCurrentSide(handler)
  if (side == null) return
  foreach (key, _bit in wopFc.switches) {
    let obj = handler.scene.findObject($"offline_gai_fc_{key}")
    if (checkObj(obj))
      side.fire[key] = obj.getValue() == 1
  }
  foreach (key, _b in wopFc.bounds) {
    let obj = handler.scene.findObject($"offline_gai_fc_{key}")
    if (checkObj(obj))
      side.fire[key] = wopFc.checked(key, obj.getValue().tointeger())
  }
  if (!handler.groundAiDraft.independentSides)
    handler.groundAiDraft.ally = cloneSideConfig(side)
  refreshWop(handler, side)
  gaiSetText(handler, "offline_gai_status", "已修改，保存后下一场生效")
}
function onGaiHuman(handler) {
  if (!handler.isValid() || !checkObj(handler.scene) || handler.isFillingSettings)
    return
  let side = gaiCurrentSide(handler)
  if (side == null) return
  side.preset = "custom"
  side.weights = {basic=0, standard=55, hard=40, nightmare=5}
  side.reactionPct = 115
  side.accuracyPct = 95
  side.turretPct = 100
  side.awarenessPct = 95
  side.nightmareOmniscient = false
  side.fire = wopFc.make()
  if (!handler.groundAiDraft.independentSides)
    handler.groundAiDraft.ally = cloneSideConfig(side)
  syncGaiControls(handler)
  gaiSetText(handler, "offline_gai_status", "标准 55% / 困难 40% / 噩梦 5%，全知关。待保存")
}
