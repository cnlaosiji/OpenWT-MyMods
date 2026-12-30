// Screen a short withdrawal corridor again each navigation tick.
// No enemy lookup, weapon or turret control.
[never_inline]
def private wc_clear(unit : Unit const?; ctx : AiModNavCtx const&; p : float3) : bool
  let delta = p-ctx.myPos
  let span = aimod_xz_length(delta)
  if span < 1.0 || span > 25.0 || abs(delta.y) > 0.31*span || dot(delta,ctx.myFwd) > -0.45*span
    return false
  if !das_is_in_battle_area(p,true,unit.army,0.0,false,false) || aimod_in_enemy_spawn_zone(p,unit.army,ctx.myEffTeam,ctx.enemySpawnPos,28.0)
    return false
  if ctx.now-g_aimod_states[ctx.slot].lastDamageAt < 3.0 && g_aimod_states[ctx.slot].unseenFlankHit
    return false
  var mid = ctx.myPos+delta*0.5
  let probe = mid
  if !aimod_snap_to_ground(probe,ctx.myPos.y,mid) || abs(mid.y-probe.y) > 1.5
    return false
  if aimod_solid_wall_blocked(ctx.myPos,p,ctx.halfWidth,span)
    return false
  for i in range(g_aimod_snap_count)
    assume ally = g_aimod_snap[i]
    if !ally.isGround || ally.effTeam != ctx.myEffTeam || ally.eid == ctx.eid
      continue
    let rel = ally.pos-ctx.myPos
    let fraction = clamp(dot(rel,delta)/max(1.0,length_sq(delta)),0.0,1.0)
    let clear = ctx.halfWidth + ally.halfWidth + 1.0
    if aimod_xz_dist_sq(ally.pos,ctx.myPos+delta*fraction) < clear*clear
      return false
  return true

// GC102-045 R2. Compare two outgoing self-height rays to a confirmed visual fix.
[never_inline]
def private wc045_exposure(u : Unit const?; point : float3) : int
  if u==null || !aimod_is_finite_v3(point) || !aimod_is_finite_v3(u.pos)
    return 0
  let center = u.unitTm * u.boundingBox.center
  let rise = u.unitTm[1]*(u.boundingBox.width.y*0.30)
  let high = center+rise
  let low = center-rise
  if (!aimod_is_finite_v3(high) || !aimod_is_finite_v3(low) || high.y-low.y<0.6 ||
      high.y-low.y>3.5 || length_sq(center-u.pos)>100.0 || length_sq(point-center)<10000.0)
    return 0
  if rayhit_smoke_occluders(high,point) || !aimod_has_high_los(high,point)
    return 0
  let solids = ETF_LMESH | ETF_HEIGHTMAP | ETF_RI | ETF_RI_PHYS | ETF_STRUCTURES
  let upperDir = normalize(point-high)
  let lowerDir = normalize(point-low)
  if rayhit_normalized(high,upperDir,28.0,solids,-1)
    return 0
  return rayhit_normalized(low,lowerDir,28.0,solids,-1) ? 2 : 1

// A conservative exclusion around the launcher, forward drop fan and friendly firing lanes.
[never_inline]
def private wc045_clear(u : Unit const?; team : int; axis : float3; now,frame : float) : bool
  if (u==null || (team!=1 && team!=2) || g_aimod_snap_count<=0 || g_aimod_snap_count>=AIMOD_MAX_SNAP_UNITS ||
      !(frame>=g_aimod_snap_frame && frame-g_aimod_snap_frame<=0.15))
    return false
  var selfSeen = false
  for i in range(g_aimod_snap_count)
    assume mate = g_aimod_snap[i]
    if !mate.isGround || mate.effTeam!=team
      continue
    if mate.eid==u.eid
      selfSeen = true
      continue
    if !aimod_is_finite_v3(mate.pos) || !aimod_is_finite_v3(mate.vel)
      return false
    let slot = aimod_snap_ground_bot_slot(mate,team)
    var priority = mate.isPlayer || slot<0
    if slot>=0
      let age = now-g_aimod_states[slot].lastShotFiredAt
      priority = priority || (age>=0.0 && age<=4.0)
    for j in range(3)
      let delta = mate.pos+mate.vel*(float(j)*0.65)-u.pos
      let along = dot(delta.xz,axis.xz)
      let radius = priority ? 44.0 : 26.0
      if length_sq(delta.xz)<radius*radius
        return false
      if along>=-120.0 && along<=55.0 && length_sq(delta.xz-axis.xz*along)<900.0
        return false
      if !priority || along>55.0 || along< -500.0
        continue
      if mate.isPlayer || slot<0
        if length_sq(delta.xz-axis.xz*along)<3025.0
          return false
      else
        assume ally = g_aimod_states[slot]
        let age = now-ally.lastVisualTargetAt
        let line = ally.lastVisualTargetPos-mate.pos
        if !(age>=0.0 && age<=1.5) || !aimod_is_finite_v3(line) || length_sq(line.xz)<1.0
          if length_sq(delta.xz-axis.xz*along)<3025.0
            return false
        else
          let drop = axis*22.0-delta
          let t = clamp(dot(drop.xz,line.xz)/length_sq(line.xz),0.0,1.0)
          if length_sq(drop.xz-line.xz*t)<2025.0
            return false
  return selfSeen

[never_inline]
def private wc045_pressure(u : Unit const?; now,frame : float) : bool
  if u==null
    return false
  let slot = aimod_find_slot(u.eid)
  if slot<0
    return false
  assume st = g_aimod_states[slot]
  assume life = st.wcLife
  let age = now-life.guardHit
  let seen = now-st.lastVisualTargetAt
  if (life.epoch!=wc_epoch || age<0.45 || age>1.8 || seen<0.0 || seen>0.45 ||
      st.lastVisualTargetEid==INVALID_ENTITY_ID || st.lastVisualTargetEid!=st.lastDamageAttacker ||
      st.lastVisualTargetPos==float3(0.0) || st.gc045Pressure!=life.guardHit ||
      life.guardSlip || life.safety!=WC_OK || wf_recovering(slot,now) || st.retreatUntil>now ||
      st.needHullAimAssist || st.pivotActive || !aimod_primary_gun_reloading(u,now))
    return false
  let point = st.lastVisualTargetPos
  let delta = point-u.pos
  let dist = length(delta)
  if !(dist>=500.0 && dist<12000.0) || !aimod_is_finite_v3(delta) || length_sq(delta.xz)<1.0
    return false
  let axis = aimod_xz_normalize(delta,float3(0.0))
  if dot(axis,u.unitTm[0])<0.70
    return false
  let exposure = wc045_exposure(u,point)
  if exposure==0
    return false
  if exposure==1 && dist<1650.0
    // Existing posture window, measured offset and ongoing pressure are required in open terrain.
    let alignment = dot(axis,u.unitTm[0])
    if (dist<1100.0 || age<1.15 || life.duel.poseUntil<=now || alignment<0.90 || alignment>0.985 ||
        !st.servoLimitsReady || st.servoLimits.y-st.servoLimits.x<359.0 || st.profile.hasLimitedTurret ||
        st.profile.isWheeled || !life.kit.ready || life.kit.front<70.0 || life.kit.flank<30.0)
      return false
  let team = aimod_unit_effective_team(get_int(u.eid,"team") ?? 0,u)
  return wc045_clear(u,team,axis,now,frame)

[never_inline]
def private wc_guard_smoke(var u : Unit?; var l : WcLife&; now,dt,frame : float)
  if (wc_epoch==0u || l.epoch!=wc_epoch || dt<=0.0 || now<l.guardHit || now-l.guardHit>1.8 ||
      now<l.guardSmokeAt || u==null || !u.isAlive || u.isDelayed || u.isLoading || u.isHumanPlayer ||
      u.weap==null || as_gm(u)==null)
    return
  l.guardSmokeAt = now+0.4
  let wcSmokeFrom = u.pos+float3(0.0,1.8,0.0)
  let wcSmokeTo = wcSmokeFrom+u.unitTm[0]*8.0
  if rayhit_smoke_occluders(wcSmokeFrom,wcSmokeTo)
    return
  if u.isReadyToDie
    return
  let mask = wc210_smoke_mask(to_lower(get_string(u.eid,"unit__className","")))
  if mask==0
    return
  // GC102-045: a hit notification alone includes harmless glances. Use own state only.
  var wcKnown = false
  var wcLoaded = false
  var wcBurning = false
  var wcDisabled = false
  let wcOwnEid = u.eid
  query(wcOwnEid) <| $ [es] (vehicle_net_phys : VehiclePhysActor; fire_damage__isBurn : bool)
    assume dmg = vehicle_net_phys.phys.currentState.damageState
    wcKnown = true
    wcBurning = fire_damage__isBurn
    wcDisabled = !dmg.allowMoveControl || dmg.driverReadyness<=0.0 || dmg.engineReadyness<0.25 || dmg.trackLBroken || dmg.trackRBroken
  if !wcBurning
    var wcBroken = false
    var wcWorking = false
    var wcCanReply = false
    foreach_primary_gun(u.weap.Weapons) <| $(weapon)
      if weapon==null || weapon.isDummyGun
        return
      let primary = as_gun(weapon)
      if primary==null
        return
      if primary.isInoperable
        wcBroken = true
      else
        wcWorking = true
        if weapon.countBullets>0
          wcLoaded = true
        if primary.isReadyToShoot && weapon.countBullets>0 && primary.currentBulletSet.bulletsCount>0
          wcCanReply = true
    if wcCanReply
      return
    let emergency045 = (wcBroken && !wcWorking) || (wcDisabled && wcWorking)
    if !emergency045 && (!wcKnown || !wcLoaded || !wcWorking || !wc045_pressure(u,now,frame))
      return
  var requested = false
  unsafe
    var triggers = addr(u.weap.Weapons)
    get_weapons_for_edit(*triggers) <| $(var weapons : array<Weapon?>#)
      for w in weapons
        if requested || w==null || w.isDummyGun || w.countBullets<=0
          continue
        var found = false
        for slotNo in range(1,8)
          if (mask & (1<<slotNo))==0
            continue
          let id = get_trigger_no_by_name("gunner{slotNo}")
          if id>=0 && id!=get_trigger_no_by_name("gunner0") && id==int(w.trigger_no)
            found = true
            break
        if !found
          continue
        // Rocket launchers need not expose a Gun. Require a live loaded Weapon.
        let gun = as_gun(w)
        if gun!=null && (gun.isInoperable || !gun.isReadyToShoot || gun.currentBulletSet.bulletsCount<=0)
          continue
        shots(*w,1,0.0,triggers,dt,frame,false)
        requested = true
  if requested
    l.guardSmokeAt = now+26.0

[never_inline]
def private wc_guard_mobile(ctx : AiModNavCtx const&) : bool
  if (!g_aimod_states[ctx.slot].spawnCleared || wf_recovering(ctx.slot,ctx.now) || ctx.aliveCrew<=0 || ctx.navLockedOut || ctx.isShooting || ctx.engReady<0.25 || !aimod_slot_uses_route_b(ctx.slot) ||
      g_aimod_snap_count<=0 || g_aimod_snap_count>=AIMOD_MAX_SNAP_UNITS ||
      wc_frameAt<g_aimod_snap_frame || wc_frameAt-g_aimod_snap_frame>0.15)
    return false
  var ok = false
  query(ctx.eid) <| $ [es] (vehicle_net_phys : VehiclePhysActor; openwt_ai__leftTrackBroken,openwt_ai__rightTrackBroken,openwt_ai__servicing : bool;
      repair_system_remaining_repair_time,repair_system_delay_time_to_repair : float; fire_damage__isBurn : bool)
    assume dmg = vehicle_net_phys.phys.currentState.damageState
    ok = (!openwt_ai__leftTrackBroken && !openwt_ai__rightTrackBroken && !openwt_ai__servicing &&
      repair_system_remaining_repair_time<=0.0 && repair_system_delay_time_to_repair<=0.0 && !fire_damage__isBurn &&
      dmg.allowMoveControl && !dmg.trackLBroken && !dmg.trackRBroken && dmg.driverReadyness>0.0 && dmg.engineReadyness>=0.25)
  return ok

def private wc_guard_width(p,axis : float3; width : float) : bool
  if v23_grid_is_ready()
    return wc_width_ok(p,axis,width)
  let side = float3(-axis.z,0.0,axis.x)*width
  for i in range(2)
    let edge = i==0 ? p+side : p-side
    var q = edge
    if !aimod_nav_project_point(q,float3(1.0,2.0,1.0)) || aimod_xz_dist_sq(q,edge)>0.49 || abs(q.y-edge.y)>0.8
      return false
  return true

def private wc_guard_room(ctx : AiModNavCtx const&; to : float3) : bool
  let path = to-ctx.myPos
  for i in range(g_aimod_snap_count)
    assume a = g_aimod_snap[i]
    if !a.isGround || a.effTeam!=ctx.myEffTeam || a.eid==ctx.eid
      continue
    let radius = max(ctx.halfLength,ctx.halfWidth)+max(a.halfLength,a.halfWidth)+0.8
    for k in range(3)
      let rel = a.pos+a.vel*(0.32*float(k))-ctx.myPos
      let t = clamp(dot(rel.xz,path.xz)/max(0.1,length_sq(path.xz)),0.0,1.0)
      if length_sq(rel.xz-path.xz*t)<radius*radius
        return false
  return true

[never_inline]
def private wc_guard_path(unit : Unit const?; ctx : AiModNavCtx const&; dest : float3) : bool
  let span = length(dest.xz-ctx.myPos.xz)
  if (!(span>=1.0 && span<=11.0) || dot(dest-ctx.myPos,ctx.myFwd)> -0.985*span ||
      abs(dest.y-ctx.myPos.y)>0.24*span || !wc_clear(unit,ctx,dest) ||
      !wc_guard_room(ctx,dest) || !aimod_navmesh_goal_reachable(ctx.myPos,dest))
    return false
  for k in range(1,4)
    let p = ctx.myPos+(dest-ctx.myPos)*(0.25*float(k))
    var q = p
    if (!aimod_snap_to_ground(p,ctx.myPos.y,q) || abs(q.y-p.y)>0.65 ||
        !das_is_in_battle_area(q,true,unit.army,0.0,false,false) || aimod_in_enemy_spawn_zone(q,unit.army,ctx.myEffTeam,ctx.enemySpawnPos,28.0) ||
        !wc_guard_width(q,ctx.myFwd,ctx.halfWidth))
      return false
  if !wc_guard_width(dest,ctx.myFwd,ctx.halfWidth)
    return false
  var near : UdkNeighbor[8]
  let n = aimod_nav_r3_collect_neighbors(ctx,near)
  assume radar = g_udk_rear_radars[ctx.slot]
  radar.valid = false
  udk_r3_scan_rear_radar(ctx.myPos,unit.unitTm,ctx.halfWidth,ctx.halfLength,
    atan2(ctx.myFwd.z,ctx.myFwd.x)+3.14159265,ctx.now,near,n,radar)
  return radar.valid && radar.rearClearCenter>=ctx.halfLength+span+0.7 && min(radar.rearClearLeft,radar.rearClearRight)>=ctx.halfLength+1.1

[never_inline]
def private wc_guard_pivot(unit : Unit const?; ctx : AiModNavCtx const&; var l : WcLife&) : bool
  if !g_udk_phys_caps[ctx.slot].isTracked || !g_udk_phys_caps[ctx.slot].canPivot || ctx.speed>0.65 || !wc_guard_room(ctx,ctx.myPos)
    return false
  if ctx.now>=l.guardTurnAt
    if l.guardAxis==float3(0.0) || dot(l.guardAxis,ctx.myFwd)<0.93
      l.guardAxis = ctx.myFwd
    l.guardSide = -l.guardSide
    l.guardTurnAt = ctx.now+1.65
    l.guardUntil = ctx.now+0.92
  if ctx.now>=l.guardUntil
    return false
  let face = aimod_rotate_xz(l.guardAxis,ctx.sideSign*l.guardSide*0.20)
  if dot(face,ctx.myFwd)>0.998
    return false
  let side = float3(-face.z,0.0,face.x)
  for i in range(4)
    let edge = ctx.myPos+face*(i<2 ? ctx.halfLength : -ctx.halfLength)+side*(i%2==0 ? ctx.halfWidth : -ctx.halfWidth)
    var ground = edge
    if (!aimod_snap_to_ground(edge,ctx.myPos.y,ground) || abs(ground.y-ctx.myPos.y)>0.95 ||
        !das_is_in_battle_area(ground,true,unit.army,0.0,false,false) ||
        aimod_in_enemy_spawn_zone(ground,unit.army,ctx.myEffTeam,ctx.enemySpawnPos,28.0) ||
        aimod_solid_wall_blocked(ctx.myPos,ground,0.45,length(ground-ctx.myPos)+0.45))
      return false
  assume target = g_udk_phys_targets[ctx.slot]
  target.pivotInPlace = true
  target.useTargetYaw = true
  target.targetYaw = atan2(face.z,face.x)
  return true

[never_inline]
def private wc_guard_slip(unit : Unit const?; ctx : AiModNavCtx const&; caps : AiModNavCaps const&) : int
  assume s = g_aimod_states[ctx.slot]
  assume l = s.wcLife
  let active = l.guardSlip
  let age = ctx.now-l.guardHit
  if !active && (l.safety!=WC_OK || age<0.0 || age>1.4 || ctx.now<l.guardSlipAfter || ctx.speed>1.25)
    return WC_OK
  let allow = (!caps.insideZone && !aimod_nav_is_capturing(ctx,caps) && l.duel.action==0 && !g_udk_peeks[ctx.slot].active &&
    !s.needHullAimAssist && !s.profile.isAutocannon && !s.profile.hasLimitedTurret && s.retreatUntil<=ctx.now &&
    wf_bot[ctx.slot].duckUntil<=ctx.now && wf_bot[ctx.slot].orderUntil<=ctx.now && ctx.engReady>=0.95 &&
    !ctx.gunDead && ctx.aliveCrew>=3 && aimod_primary_gun_reloading(unit,ctx.now) && wc_guard_mobile(ctx))
  if active
    if allow && ctx.now<l.guardSlipEnd && aimod_xz_dist_sq(ctx.myPos,l.refuge)>4.0 && wc_guard_path(unit,ctx,l.refuge)
      return WC_WITHDRAW
    l.guardSlip = false
    l.safety = WC_OK
    l.guardPivot = false
    return WC_SHELTER
  if !allow
    return WC_OK
  l.guardSlipAfter = ctx.now+2.0
  let seen = ctx.now-s.lastVisualTargetAt
  let known = seen>=0.0 && seen<1.5 && s.lastVisualTargetPos!=float3(0.0)
  let eye = float3(0.0,1.55,0.0)
  if known && !aimod_has_high_los(ctx.myPos+eye,s.lastVisualTargetPos)
    return WC_OK
  var found = false
  var choice = ctx.myPos
  for i in range(2)
    let raw = ctx.myPos-ctx.myFwd*(i==0 ? 6.0 : 10.0)
    var p = raw
    if !wf_project_nav(unit,ctx,raw,p) || aimod_xz_dist_sq(p,raw)>0.64 || !wc_guard_path(unit,ctx,p)
      continue
    let screened = known && !aimod_has_high_los(p+eye,s.lastVisualTargetPos)
    if !found || screened
      found = true
      choice = p
    if screened || !known
      break
  if !found
    return WC_OK
  l.refuge = choice
  l.guardSlip = true
  l.guardSlipEnd = ctx.now+3.0
  l.guardSlipAfter = ctx.now+14.0
  l.safety = WC_WITHDRAW
  g_udk_ref_expire[ctx.slot] = 0.0
  aimod_clear_via(ctx.slot)
  return WC_WITHDRAW

[never_inline]
def private wc_local(unit : Unit const?; ctx : AiModNavCtx const&; alert : float; caps : AiModNavCaps const&) : int
  assume st = g_aimod_states[ctx.slot]
  assume l = st.wcLife
  let age = ctx.now-st.lastDamageAt
  let seen = ctx.now-st.lastVisibleEnemyAt
  let threatened = (age>=0.0 && age<=8.0) || alert>0.0 || (seen>=0.0 && seen<=2.5)
  let weak = (ctx.aliveCrew > 0 && ctx.aliveCrew <= 2) || ctx.engReady < 0.50
  if !ctx.gunDead && !weak
    let slip = wc_guard_slip(unit,ctx,caps)
    if slip!=WC_OK
      return slip
  elif l.guardSlip
    l.guardSlip = false
    l.safety = WC_OK
  let moving = l.safety == WC_WITHDRAW
  let arrived = moving && aimod_xz_dist_sq(ctx.myPos,l.refuge) <= 4.0
  let mobile = (ctx.gunDead || weak) && threatened && wc_guard_mobile(ctx)
  var clear = false
  l.guardPivot = false
  if moving
    clear = mobile && !arrived && wc_guard_path(unit,ctx,l.refuge)
  elif mobile && ctx.now>=l.retryAt && ctx.speed<4.5
    for i in range(2)
      let p = ctx.myPos-ctx.myFwd*(i==0 ? 9.0 : 5.5)
      var snapped = p
      if wf_project_nav(unit,ctx,p,snapped) && aimod_xz_dist_sq(snapped,p)<0.64 && wc_guard_path(unit,ctx,snapped)
        l.refuge = snapped
        clear = true
        break
    if !clear
      l.retryAt = ctx.now+2.0
  let before = l.safety
  let result = wc_survive(l,ctx.now,ctx.gunDead,weak,threatened,clear,arrived)
  if result==WC_SHELTER && ctx.gunDead && mobile && !moving
    l.guardPivot = wc_guard_pivot(unit,ctx,l)
  else
    l.guardAxis = float3(0.0)
    l.guardTurnAt = -1.0
  if result != before
    wc_next = min(wc_next,ctx.now+0.5)
    g_udk_ref_expire[ctx.slot] = 0.0
    aimod_clear_via(ctx.slot)
  return result

[never_inline]
def private wc_apply_order(var ctx : AiModNavCtx&; caps : AiModNavCaps const&) : bool
  assume st = g_aimod_states[ctx.slot]
  assume l = st.wcLife
  if !wc_commanded(ctx.slot,ctx.now) || !caps.valid[l.goal] || ctx.navLockedOut
    return false
  if (l.duel.action!=0 || st.retreatUntil > ctx.now || g_udk_peeks[ctx.slot].active || wf_bot[ctx.slot].orderUntil > ctx.now ||
      wf_bot[ctx.slot].duckUntil > ctx.now || wf_recovering(ctx.slot,ctx.now) ||
      (ctx.now-st.lastVisibleEnemyAt < 4.0 && st.lastVisibleEnemyDist < 120.0))
    wc_revoke(l)
    return false
  if ctx.curGoal != l.goal
    if caps.insideZone && caps.owner[ctx.curGoal] != ctx.myEffTeam
      wc_revoke(l)
      return false
    aimod_nav_set_cap_goal(ctx,caps,l.goal)
    aimod_clear_via(ctx.slot)
    g_udk_ref_expire[ctx.slot] = 0.0
    g_udk_via_goal[ctx.slot] = -1
    g_udk_via_expire[ctx.slot] = 0.0
  return true

