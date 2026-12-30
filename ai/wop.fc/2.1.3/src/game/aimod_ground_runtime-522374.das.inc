wopReady && fireRequested && rangeReady && heldOk && bot.reactionTarget == openwt_ai__target && now >= bot.reactionReadyAt
      if bot.wopRollLogs<5 && !openwt_ai__antiAir && !airContact
        bot.wopRollLogs++
        let ownKph = aimod_xz_length(shooterVel)*3.6
        let otherKph = aimod_xz_length(targetVel)*3.6
        let rollDist = length(targetCenter-gunPos)
        print("WOP_ROLL actor={unit__missionName} era={openwt_ai__era} kph={ownKph} targetKph={otherKph} metres={rollDist} side={rollingMiss.x} up={rollingMiss.y} held={bot.wopHeld} ms={holdMs} shakeX={bot.wopShake.x} shakeY={bot.wopShake.y} riskX={rollingRisk.x} riskY={rollingRisk.y}\n")