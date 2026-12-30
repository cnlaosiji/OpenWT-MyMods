function commandMark(team, target, position, requested) {
  if (!wcRB() || !sync() || team != get_player_army_for_hud() || (team != 1 && team != 2)
      || target == ecs.INVALID_ENTITY_ID)
    return false
  let coords = unpackPosition(position)
  if (coords == null || (requested && (lastClock < wcLastAir || lastClock-wcLastAir > 6.5
      || !is_player_unit_alive() || !["aviation","helicopters"].contains(profile.getUnitGroup(get_player_unit_name())))))
    return false
  return addMarker("ai",coords,target.tostring(),requested)
}

return freeze({ requestAir, commandMark,