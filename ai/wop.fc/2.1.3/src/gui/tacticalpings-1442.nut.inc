// The locally-controlled plane asks the server for one recent difficult contact.
local wcLastAir = -100.0
local wcLastSound = -100.0
local wcLastAuto = -100.0
local wcHistory = []

function wcRB() {
  let b = getBattle()
  return b?.modeRules?.id == "offline_army_realistic" && b?.modeRules?.group == "army"
    && (b?.difficulty ?? b?.modeRules?.difficulty) == "realistic"
}

function wcReset() {
  wcLastAir = -100.0
  wcLastSound = -100.0
  wcLastAuto = -100.0
  wcHistory = []
}

function wcAllow(pos, source, requested) {
  if (lastClock - wcLastAuto < (requested ? 2.5 : 8.0))
    return false
  wcHistory = wcHistory.filter(@(m) lastClock - m.at < 25.0)
  foreach (m in wcHistory) {
    let dx = m.pos[0] - pos[0]
    let dz = m.pos[2] - pos[2]
    if (m.source == source || (lastClock - m.at < 18.0 && dx*dx+dz*dz < 7225.0))
      return false
  }
  local count = 0
  foreach (m in markers) {
    if (m.kind == "ai" || (m.kind == "squad" && m.source != "squad:player"))
      count++
    let dx = m.pos[0] - pos[0]
    let dz = m.pos[2] - pos[2]
    if (dx*dx+dz*dz < 7225.0)
      return false
  }
  return count < 2 && markers.len() < MAX_MARKS
}

// Fan out *accepted* marks on an immutable event. The native player ping event
// is later repurposed by the stock turret-look system and loses its team field.
function wcHint(kind, team, coords, target=ecs.INVALID_ENTITY_ID) {
  if (!wcRB() || (team != 1 && team != 2))
    return
  ecs.g_entity_mgr.createEntity("openwt_combat_record", {
    openwt_event__kind = kind,
    openwt_event__victim = target,
    openwt_event__participants = team,
    openwt_event__part = "|".join(coords.map(@(v) v.tostring())),
    openwt_event__ttl = 1.5
  })
}

