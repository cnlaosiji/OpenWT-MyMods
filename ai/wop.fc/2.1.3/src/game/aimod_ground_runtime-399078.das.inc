  if wc_frameAt != act.curTime
    wc_running = false
    wc_epoch = 0u
    wc_session = 0u
  if wc_epoch != 0u && openwt_ai__servicing && openwt_ai__enabled && task_speed__ordinary && !openwt_ai__antiAir
    let wcSlot = aimod_find_slot(eid)
    if wcSlot >= 0
      wc_observe(g_aimod_states[wcSlot].wcLife,wc_epoch,float(get_app().usefulTotalTime),true)
  if wc_epoch!=0u && AIMOD_ENABLED && AIMOD_ENABLE_NAV_OVERRIDE && task_speed__ordinary && openwt_ai__enabled && !openwt_ai__antiAir
    let wcGuardSlot = aimod_find_slot(eid)
    if wcGuardSlot>=0
      assume wcGuard = g_aimod_states[wcGuardSlot].wcLife
      if wcGuard.guardHit>=0.0 && float(get_app().usefulTotalTime)-wcGuard.guardHit<=1.8 && !aimod_is_player_actor(unit__ref.unit,unit__missionName)
        wc_guard_smoke(unit__ref.unit,wcGuard,float(get_app().usefulTotalTime),act.dt,act.curTime)
