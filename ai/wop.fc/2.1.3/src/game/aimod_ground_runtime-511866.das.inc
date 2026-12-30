  if hasClearShot && !airContact && fcTrees && mod_wop_fc_blocked(gunPos, targetCenter)
    hasClearShot = false
  let leafAtAim = hasClearShot && !airContact && !openwt_ai__antiAir ? mod_wop_fc_leaf(gunPos,targetCenter,mod_wop_fc_sensitivity(eid,fcFlagsWop)) : 0.0
  if leafAtAim>=1.0
    hasClearShot = false
    if (bot.watch.leafMask & 4)==0
      bot.watch.leafMask = bot.watch.leafMask | 4
      print("WOP_LEAF hold actor={uint(eid)} target={uint(openwt_ai__target)}\n")
  if !hasClearShot
    bot.wopTarget = INVALID_ENTITY_ID
