  if !openwt_ai__antiAir && !airContact && holdMs>0
    heldOk = mod_wop_fc_window(bot.wopHeld,droveTurret && aligned,sameTarget,sampleDt,holdMs)
    if wopReady && fireRequested && rangeReady && bot.reactionTarget==openwt_ai__target && now>=bot.reactionReadyAt && !heldOk && bot.wopBlocks<2
      bot.wopBlocks++
      print("WOP_GATE wait actor={unit__missionName} held={bot.wopHeld} ms={holdMs}\n")
  else
    bot.wopHeld = -1.0
