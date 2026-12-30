  if wc_commanded(slot,now) && g_aimod_states[slot].wcLife.goal == ctx.curGoal
    if wc_flank(unit,ctx,caps)
      outPosture = 2
      return true
    let wcDuty = g_aimod_states[slot].wcLife.duty
    let wcRole = wcDuty == WC_SUPPORT ? AIMOD_ROLE_TD_SNIPER : wcDuty == WC_FLANK ? AIMOD_ROLE_LIGHT_FLANKER : AIMOD_ROLE_HEAVY_BRAWLER
    var wcPos = aimod_compute_v3_role_anchor(capCenter,capRadius,ctx.friendlySpawnPos,ctx.enemySpawnPos,
      wcRole,ctx.formationSlot,wcDuty == WC_GUARD,false)
    if wcDuty == WC_LINE
      let wcAxis = aimod_xz_normalize(capCenter-ctx.friendlySpawnPos,ctx.myFwd)
      let wcSpread = 0.65+0.17*float(ctx.formationSlot%4)
      wcPos = capCenter + aimod_rotate_xz(wcAxis,ctx.sideSign*wcSpread)*clamp(capRadius+12.0,36.0,115.0)
    var wcProjected = true
    if wcDuty == WC_CAPTURE
      let wcDir = aimod_xz_normalize(ctx.friendlySpawnPos-capCenter,ctx.myFwd)
      wcPos = capCenter + aimod_rotate_xz(wcDir,ctx.sideSign*0.45)*min(18.0,capRadius*0.38)
      if v23_grid_is_ready() && !wc_cap_site(capCenter,capRadius,ctx.halfWidth,wcPos)
        wcProjected = false
    var wcLanded = wcPos
    if (wcProjected && aimod_snap_to_ground(wcPos,ctx.myPos.y,wcLanded) && aimod_dest_within_combat_envelope(unit,ctx,caps,wcLanded) &&
        (wcDuty!=WC_CAPTURE || capRadius>16.0 || wf_open_clearance(wcLanded)) &&
        !aimod_in_enemy_spawn_zone(wcLanded,unit.army,ctx.myEffTeam,ctx.enemySpawnPos,28.0))
      ctx.destination = wcLanded
      ctx.stagingOverwatch = wcDuty != WC_CAPTURE
      outPosture = wcDuty == WC_SUPPORT ? 0 : wcDuty == WC_FLANK ? 2 : wcDuty == WC_GUARD ? 4 : 1
      return wcDuty == WC_CAPTURE
    wc_revoke(g_aimod_states[slot].wcLife)
