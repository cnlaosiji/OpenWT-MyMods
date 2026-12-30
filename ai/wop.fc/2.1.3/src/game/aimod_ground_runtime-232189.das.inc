  if (wc_epoch!=0u && navTargetVisible && mobilityOk && !servicing && !bothTracksBroken &&
      g_udk_phys_states[slot].pivotStallSec<0.60 && !g_udk_phys_states[slot].pivotDriveAssist)
    var yaw045 = 0.0
    if wc045_heading(unit,ctx,caps,targetEid,yaw045)
      assume drive045 = g_udk_phys_targets[slot]
      drive045.pivotInPlace = true
      drive045.useTargetYaw = true
      drive045.targetYaw = yaw045
      g_aimod_states[slot].pivotActive = true
      wf_bot[slot].nextPosture = now+1.6
      outRouteWaypoint = ctx.myPos
      outRouteThink = 0.20
      aimod_commit_move_cmd(unit,slot,ctx.myPos,0.0,false,AIMOD_NAV_SRC_HOLD,AIMOD_HOLD_COMBAT_AIM,now)
      drive045.expireAt = min(drive045.expireAt,now+0.32)
      return true
