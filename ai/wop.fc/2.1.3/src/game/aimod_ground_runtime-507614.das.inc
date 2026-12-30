  if !openwt_ai__antiAir && (fcFlagsWop & 128)!=0 && !(openwt_ai__difficulty==3 && allowOmni) && as_gm(targetUnit)!=null
    if slot<0 || !g_aimod_states[slot].watch.confirmed || g_aimod_states[slot].watch.focus!=openwt_ai__target
      if slot>=0
        g_aimod_states[slot].wopHeld = -1.0
      set_unit_attack_type(unit__ref.unit, "dont_aim")
      return

  if !openwt_ai__antiAir && wc046_hidden(slot,eid,openwt_ai__target,unit__ref.unit,targetUnit,float(get_app().usefulTotalTime))
    assume wc046Self = g_aimod_states[slot]
    wc046Self.needHullAimAssist = false
    wc046Self.fcFlags = 0
    wc046Self.fireSampleTarget = INVALID_ENTITY_ID
    wc046Self.fireAnimating = false
    wc046Self.servoWrittenValid = false
    wc046Self.aimOffsetTarget = INVALID_ENTITY_ID
    wc046Self.surfaceValid = false
    wc046Self.surfaceTarget = INVALID_ENTITY_ID
    wc046Self.reactionTarget = INVALID_ENTITY_ID
    wc046Self.engagedTargetEid = INVALID_ENTITY_ID
    wc046Self.currentTargetEid = INVALID_ENTITY_ID
    wc046Self.wopHeld = -1.0
    wc046Self.wopTarget = INVALID_ENTITY_ID
    wc046Self.watch.confirmed = false
    wc046Self.watch.focus = INVALID_ENTITY_ID
    set_unit_attack_type(unit__ref.unit,"dont_aim")
    return
