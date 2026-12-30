}

function requestAir() {
  if (!wcRB() || !sync() || !is_player_unit_alive() || lastClock - wcLastAir < 12.0)
    return false
  let team = get_player_army_for_hud()
  if (team != 1 && team != 2)
    return false
  if (!["aviation","helicopters"].contains(profile.getUnitGroup(get_player_unit_name())))
    return false
  ecs.g_entity_mgr.createEntity("openwt_combat_record", {
    openwt_event__kind = "wc_air_request",
    openwt_event__participants = team,
    openwt_event__ttl = 1.5
  })
  wcLastAir = lastClock
  return true
