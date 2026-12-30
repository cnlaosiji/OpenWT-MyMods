  var wopReady = true
  var rollingMiss = float2(0.0)
  var rollingRisk = float2(0.0)
  var heldOk = true
  var holdMs = 0
  var aligned = false
  if !openwt_ai__antiAir && !airContact
    if bot.wopLaser < 0
      bot.wopLaser = mod_wop_fc_laser(unit__ref.unit) ? 1 : 0
    let metres = length(targetCenter - gunPos)
    let factor = mod_wop_fc_factor(metres, get_int(eid,"wop_fc__start") ?? 650, bot.wopLaser == 1)
    let penalty = mod_wop_fc_spread(eid, fcFlagsWop, factor) + 0.55*leafAtAim
    let partial = fcTrees && hasClearShot && mod_wop_fc_blocked(gunPos, targetUnit.unitTm * targetUnit.boundingBox.center)
    let waitTime = mod_wop_fc_wait(eid, fcFlagsWop, metres, factor, safeReact, bot.wopLaser == 1, partial) + 0.25*leafAtAim
    wopReady = mod_wop_fc_ready(bot.wopTarget, bot.wopSince, hasClearShot ? openwt_ai__target : INVALID_ENTITY_ID, now, waitTime)
    if (fcFlagsWop & 32768)!=0
      holdMs = get_int(eid,"wop_fc__hold") ?? 200
    if (fcFlagsWop & 16384)!=0
      wop_load_mount(unit__ref.unit,primaryTurretNo,bot.wopMount)
      if bot.wopSalt==0u
        bot.wopSalt = uint(max(0,int(now*1000.0))) | 1u
      let ownSpeed = aimod_xz_length(shooterVel)
      bot.wopMotion = mod_wop_fc_coast(bot.wopMotion,ownSpeed,now-bot.wopMotionAt)
      bot.wopMotionAt = now
      let bearing = aimod_xz_normalize(targetCenter-gunPos,hullFwd)
      let lateral = float3(-bearing.z,0.0,bearing.x)
      // Residual motion of the world-space bore relative to the unperturbed tracking solution.
      let refPoint = nativeValid ? nativeAimPoint : sightTarget
      let refDir = aimod_xz_length(refPoint-gunPos)>0.1 ? normalize(refPoint-gunPos) : bearing
      let deltaGun = gunFwd3D-refDir
      let angular = float2(dot(deltaGun,lateral),deltaGun.y)*57.29578
      if sameTarget && bot.wopAimValid && hasClearShot && length(angular)<3.0 && sampleDt>0.0
        let rate = (angular-bot.wopAimErr)/max(0.005,sampleDt)
        let mixK = min(1.0,sampleDt*7.0)
        bot.wopShake += (float2(min(12.0,abs(rate.x)),min(12.0,abs(rate.y)))-bot.wopShake)*mixK
      else
        bot.wopShake = float2(0.0)
      bot.wopAimValid = hasClearShot && length(angular)<3.0
      bot.wopAimErr = angular
      if hasClearShot && metres>250.0 && bot.wopMotion>0.0
        let kph = ownSpeed*3.6
        let tableErr = wop_curve(bot.wopMount,kph)
        rollingRisk = float2(mod_wop_fc_axis(bot.wopMount.hLimit,kph,tableErr,bot.wopShake.x),mod_wop_fc_axis(bot.wopMount.vLimit,kph,tableErr,bot.wopShake.y))
        let key = uint(eid)*0x3c6ef373u ^ uint(openwt_ai__target)*0x27d4eb2du ^ bot.aimOffsetShotSeq*0x9e3779b9u ^ bot.wopSalt
        rollingMiss = mod_wop_fc_rolling(metres,bot.wopMotion,dot(targetVel,lateral),rollingRisk,get_int(eid,"wop_fc__rolling") ?? 100,key)
        let miss = lateral*rollingMiss.x+float3(0.0,rollingMiss.y,0.0)
        if nativeValid
          nativeAimPoint += miss
        else
          sightTarget += miss
    if hasClearShot && (penalty > 0.0 || partial)
      let correction = mod_wop_fc_aim_offset(metres, muzzleVelMps, penalty, partial, uint(eid), uint(openwt_ai__target), bot.aimOffsetShotSeq, hullRight) + hullRight * (mod_wop_fc_aim_sample(uint(eid) ^ uint(openwt_ai__target) ^ bot.aimOffsetShotSeq) * min(1.5,0.0015*metres) * leafAtAim)
      if nativeValid
        nativeAimPoint += correction
      else
        sightTarget += correction
    if hasClearShot && !bot.wopLogged
      bot.wopLogged = true
      print("WOP_FC v1.3 flags={fcFlagsWop} omni={allowOmni} actor={unit__missionName} laser={bot.wopLaser} dist={metres} penalty={penalty} partial={partial} delay={waitTime} foliage={leafAtAim}\n")
