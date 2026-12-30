function refreshWop(handler, side) {
  let f = side.fire
  let enabled = {hold=f.holdOn, rolling=f.rollingOn, canopy=f.canopyOn, first=f.firstOn, far=f.farOn, laser=f.laserOn, cover=f.coverOn && f.trees, error=f.ranging, start=f.ranging || f.farOn,
    fov=f.humanView, sweep=f.humanView && f.sweepOn, scope=f.humanView && f.scopeOn, identify=f.humanView, ridge=f.humanView && f.ridgeOn,
    ridgeAt=f.humanView && f.ridgeOn, locate=f.humanView && f.bearingOn, bearing=f.humanView && f.cuesOn}
  foreach (key in ["sweepOn","scopeOn","ridgeOn","bearingOn","cuesOn"]) {
    let toggle = handler.scene.findObject($"offline_gai_fc_{key}")
    if (checkObj(toggle))
      toggle.enable(f.humanView)
  }
  gaiSetText(handler, "offline_gai_fc_hint", !f.humanView ? "当前使用旧版索敌。" : side.nightmareOmniscient ? "噩梦全知已开启，噩梦车辆跳过拟真观察。可在强度微调中关闭。" : "单一观察视角已启用。提高辨认时间倍率会延后锁敌。")
  foreach (key, _b in wopFc.bounds) {
    let obj = handler.scene.findObject($"offline_gai_fc_{key}")
    if (checkObj(obj))
      obj.enable(enabled[key])
    let val = f[key]
    let text = ["start","ridgeAt"].contains(key) ? $"{val} 米" : ["error","sweep","identify","canopy","rolling"].contains(key) ? $"{val}%" : ["scope","fov","bearing"].contains(key) ? $"{val}°" : $"{val} 毫秒"
    gaiSetText(handler, $"offline_gai_fc_{key}_text", enabled[key] ? text : "未启用")
  }
  let cover = handler.scene.findObject("offline_gai_fc_coverOn")
  if (checkObj(cover))
    cover.enable(f.trees)
  let first = f.firstOn ? f.first : 0
  let far = f.farOn ? f.far : 0
  let laser = f.laserOn ? f.laser : 0
  let a = ((first > far ? first : far) * side.reactionPct + 50) / 100
  let b = ((first > laser ? first : laser) * side.reactionPct + 50) / 100
  gaiSetText(handler, "offline_gai_fc_note", $"反应倍率 {side.reactionPct}%   ·   远射上限（无遮挡）  无激光 {a} 毫秒   /   有激光 {b} 毫秒")
}

