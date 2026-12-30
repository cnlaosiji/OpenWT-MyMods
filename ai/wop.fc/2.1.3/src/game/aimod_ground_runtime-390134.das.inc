var wcHasOrder = false
  if wc_epoch != 0u && ordinary && !antiAir && (myEffTeam == 1 || myEffTeam == 2)
    assume wcState = g_aimod_states[slot].wcLife
    wc_observe(wcState,wc_epoch,now,bothTracksBroken)
    if wcState.openingPos==float3(0.0)
      wcState.openingPos = ctx.myPos
    wcState.pace = ctx.cruise
    wcState.accel = ctx.rbMaxAccel
    let wcAction = wc_local(unit,ctx,alertTime,caps)
    if wcAction != WC_OK
      wcState.crest = WcCrest(checkAt=now+2.0)
      wcState.duel = WcDuel()
      wc_cancel_burst(wcState.mg,now)
      g_udk_peek_active[slot] = false
      g_udk_peeks[slot].active = false
      outFleeing = wcAction == WC_WITHDRAW
      outThink = 0.25
      if wcAction == WC_WITHDRAW
        outWaypoint = wcState.refuge
        outDistance = length(wcState.refuge.xz-myPos.xz)
        outStalled = 0.0
        outProgressOrigin = myPos
        outProgressTime = now
        outGoal = ctx.curGoal
        assume guardTarget = g_udk_phys_targets[slot]
        assume guardScan = g_udk_rear_radars[slot]
        // Explicit reverse bypasses forward waypoint turning. Keep the native driver and radar.
        guardTarget.pivotInPlace = false
        guardTarget.useTargetYaw = false
        guardTarget.reverseRequested = true
        guardTarget.rearRadarValid = guardScan.valid
        guardTarget.rearClearM = guardScan.rearClearCenter
        guardTarget.rearClearLeft = guardScan.rearClearLeft
        guardTarget.rearClearRight = guardScan.rearClearRight
        guardTarget.rearBestClearM = guardScan.rearBestClearM
        guardTarget.rearBestYaw = guardScan.rearBestYaw
        guardTarget.hasEscapeYaw = false
        aimod_commit_move_cmd(unit,slot,outWaypoint,clamp(outDistance*0.5,0.8,2.8),false,AIMOD_NAV_SRC_UDK_R3,AIMOD_HOLD_NONE,now)
        guardTarget.expireAt = now+0.38
        outThink = 0.18
      elif wcAction != WC_DISABLED
        outWaypoint = myPos
        outDistance = 0.0
        aimod_commit_move_cmd(unit,slot,myPos,0.0,!wcState.guardPivot,AIMOD_NAV_SRC_HOLD,AIMOD_HOLD_COMBAT_AIM,now)
        if wcState.guardPivot
          g_udk_phys_targets[slot].expireAt = min(now+0.38,wcState.guardUntil)
        aimod_nav_note_tactical_hold(ctx,outStalled)
      return
    wcHasOrder = wc_apply_order(ctx,caps)
  if !wcHasOrder &&