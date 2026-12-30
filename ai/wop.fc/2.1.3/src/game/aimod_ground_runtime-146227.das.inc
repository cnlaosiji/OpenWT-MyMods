  if wc_epoch!=0u && g_aimod_states[slot].wcLife.epoch==wc_epoch
    if now-g_aimod_states[slot].wcLife.guardHit>0.45
      g_aimod_states[slot].nextRouteAt = now
    assume pressure045 = g_aimod_states[slot]
    let previous045 = pressure045.wcLife.guardHit
    let gap045 = now-previous045
    if previous045<0.0 || gap045<0.0 || gap045>7.0 || pressure045.lastDamageAttacker!=attackerEid
      pressure045.gc045Pressure = -100.0
    elif gap045>=0.45 || pressure045.gc045Pressure==previous045
      pressure045.gc045Pressure = now
    g_aimod_states[slot].wcLife.guardHit = now
  if wc046_hidden(slot,eid,attackerEid,unit,attackerUnit,now)
    openwt_ai__think = 0.0
    return
