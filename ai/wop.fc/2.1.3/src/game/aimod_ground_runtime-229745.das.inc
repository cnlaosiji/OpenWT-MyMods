  if (wc_epoch!=0u && navTargetVisible && !ctx.retreating && !ctx.isAntiAir && !ctx.gunDead &&
      !ctx.navLockedOut && !ctx.isShooting && ctx.speed<=0.65 && !g_udk_peeks[slot].active &&
      !servicing && mobilityOk && !bothTracksBroken && g_udk_phys_states[slot].pivotStallSec<0.60 &&
      !g_udk_phys_states[slot].pivotDriveAssist && g_aimod_states[slot].wcLife.duel.action==0)
    var wc044Heading = 0.0
    let wc044Result = wc044_turn(unit,ctx,targetEid,wc044Heading)
    if wc044Result<0
      return false
    if wc044Result>0
      assume wc044Drive = g_udk_phys_targets[slot]
      wc044Drive.pivotInPlace = true
      wc044Drive.useTargetYaw = true
      wc044Drive.targetYaw = wc044Heading
      g_aimod_states[slot].lastPosture = 0
      g_aimod_states[slot].lastDestination = ctx.myPos
      g_aimod_states[slot].lastCarrot = ctx.myPos
      g_aimod_states[slot].pivotActive = true
      g_aimod_states[slot].arcGuideActive = false
      outRouteWaypoint = ctx.myPos
      outRouteThink = 0.20
      aimod_commit_move_cmd(unit,slot,ctx.myPos,0.0,false,AIMOD_NAV_SRC_HOLD,AIMOD_HOLD_COMBAT_AIM,now)
      wc044Drive.expireAt = min(wc044Drive.expireAt,now+0.32)
      ctx.pidClearCombat = false
      return true

