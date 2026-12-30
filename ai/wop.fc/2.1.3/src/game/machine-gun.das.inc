// The scheduled handler never supplies a target to the main gun. Check the
// current physical barrel ray, not just the chosen point, before every request.
def private wc_friend_blocked(selfId : EntityId; team : int; origin,dir : float3; span,frame : float) : bool
  let age = frame-g_aimod_snap_frame
  if age<0.0 || age>0.12 || g_aimod_snap_count<=0 || g_aimod_snap_count>=AIMOD_MAX_SNAP_UNITS
    return true
  for i in range(g_aimod_snap_count)
    assume s = g_aimod_snap[i]
    if s.eid==selfId || !s.isGround || s.effTeam!=team
      continue
    if wc_ally_near_ray(s.pos+float3(0.0,1.3,0.0),s.vel,origin,dir,span,s.halfWidth,s.halfLength,age)
      return true
  return false

def private wc_barrel_clear(unit,target : Unit const?; barrel : Weapon const?; team : int; point : float3; track : bool; frame : float) : bool
  var muzzle = IDENT_TM
  muzzle[3] = float3(1.0e8)
  weapon_calcShootTm(barrel,unit.unitTm,false,0,false,muzzle)
  let origin = muzzle[3]
  if !aimod_is_finite_v3(origin) || !aimod_is_finite_v3(muzzle[0]) || length_sq(origin-unit.pos)>100.0 || length_sq(muzzle[0])<0.5
    return false
  let dir = normalize(muzzle[0])
  let delta = point-origin
  let reach = dot(delta,dir)
  if !(reach>2.0 && reach<160.0) || length_sq(delta-dir*reach)>(track ? 0.36 : 3.24)
    return false
  if wc_friend_blocked(unit.eid,team,origin,dir,reach,frame)
    return false
  let rayEnd = origin+dir*reach
  return (ground_ai_surface_depth(unit.eid,target.eid,origin,rayEnd)>0.0 &&
    !rayhit_smoke_occluders(origin,rayEnd) && !aimod_ray_blocked_by_hard_cover(origin,dir,max(0.5,reach-2.0)))

// Validate the current belt before touching a mount or asking for a shot.
// Native aimod_current_bullet guards the loaded set and the per-belt index.
def private wc_small_mg(w : Weapon const? implicit) : bool
  if w==null || w.isDummyGun || w.prop.launcher || w.countBullets<=0
    return false
  let shell = aimod_current_bullet(w)
  if shell==null
    return false
  let gun = as_gun(w)
  if gun==null || gun.isInoperable || gun.currentBulletSet.bulletsCount<=0
    return false
  let ballistics = get_proj_ballistics(*shell)
  return ballistics!=null && ballistics.caliber>0.0 && ballistics.caliber<0.020

// Limit incremental requests to an explicitly identified, independently rotating MG mount.
[never_inline]
def private wc_slew_mg(var unit : Unit?; kit : WcKit const&; point : float3; dt : float)
  if kit.turretTrigger<0
    return
  for mount in unit.weap.turret
    if (int(mount.triggerGroupNo)!=int(WeaponTriggerGroups.TRIGGER_GROUP_MACHINE_GUN) || mount.gun==null ||
        int(mount.triggerNo)!=kit.turretTrigger || int(mount.weaponIndex)!=kit.turretIndex || !wc_small_mg(mount.gun))
      continue
    var muzzle = IDENT_TM
    weapon_calcShootTm(mount.gun,unit.unitTm,false,0,false,muzzle)
    if !aimod_is_finite_v3(muzzle[3]) || !aimod_is_finite_v3(muzzle[0]) || length_sq(muzzle[3]-unit.pos)>100.0 || length_sq(muzzle[0])<0.5
      return
    var yaw, pitch, curYaw, curPitch : float = 0.0
    aimod_world_dir_to_hull_angles(point-muzzle[3],unit.unitTm[0],unit.unitTm[1],unit.unitTm[2],yaw,pitch)
    aimod_world_dir_to_hull_angles(muzzle[0],unit.unitTm[0],unit.unitTm[1],unit.unitTm[2],curYaw,curPitch)
    let raw = yaw-curYaw
    let error = raw-360.0*floor((raw+180.0)/360.0)
    let rate = kit.rate*clamp(dt,0.0,0.08)
    if abs(error)>65.0 || abs(pitch-curPitch)>32.0
      return
    mount.yawLim = clamp(mount.currentState.yaw+clamp(error,-rate.x,rate.x),kit.limits.x,kit.limits.y)
    mount.pitchLim = clamp(mount.currentState.pitch+clamp(pitch-curPitch,-rate.y,rate.y),kit.limits.z,kit.limits.w)
    return

[never_inline]
def private wc_request_mg(var unit : Unit?; target : Unit const?; team : int; point : float3; track : bool;
                          dt,frame : float; var mg : WcMG&) : bool
  var requested = false
  for group in fixed_array(WeaponTriggerGroups.TRIGGER_GROUP_MACHINE_GUN,WeaponTriggerGroups.TRIGGER_GROUP_COAXIAL_GUN)
    unsafe
      var triggers = addr(unit.weap.Weapons)
      get_weapons_by_trigger_group_for_edit(*triggers,group) <| $(var weapons : array<Weapon?>#)
        var index = -1
        for weapon in weapons
          index++
          if requested || !wc_small_mg(weapon)
            continue
          let gun = as_gun(weapon)
          if gun==null || !gun.isReadyToShoot
            continue
          let barrel : Weapon const? = weapon
          if !wc_barrel_clear(unit,target,barrel,team,point,track,frame)
            continue
          mg.startAmmo = int(weapon.countBullets)
          mg.trigger = int(weapon.trigger_no)
          mg.triggerGroup = int(group)
          mg.groupIndex = index
          shots(*weapon,1,0.0,triggers,dt,frame,false)
          requested = true
    if requested
      break
  return requested

// Only prompt an idle ally to refresh perception after a belt decrement.
// A short-lived 60 m sector can influence an undermanned objective, never fire permission.
[never_inline]
def private wc_cue(var unit : Unit?; team,slot : int; now : float)
  assume mg = g_aimod_states[slot].wcLife.mg
  if mg.trigger<0 || now-mg.lastCue<6.0 || now>mg.nextRound+0.40
    return
  var consumed = false
  for group in fixed_array(WeaponTriggerGroups.TRIGGER_GROUP_MACHINE_GUN,WeaponTriggerGroups.TRIGGER_GROUP_COAXIAL_GUN)
    if int(group)!=mg.triggerGroup
      continue
    get_weapons_by_trigger_group(unit.weap.Weapons,group) <| $(weapons : array<Weapon const? const> const#)
      var index = -1
      for w in weapons
        index++
        if index==mg.groupIndex && w!=null && !w.isDummyGun && int(w.trigger_no)==mg.trigger && int(w.countBullets)<mg.startAmmo
          consumed = true
  if !consumed
    return
  mg.trigger = -1
  mg.lastCue = now
  wc_stats.cues++
  let seen = g_aimod_states[slot].wcLife.duel.fix
  let area = float3(60.0*floor(seen.x/60.0)+30.0,0.0,60.0*floor(seen.z/60.0)+30.0)
  for i in range(g_aimod_snap_count)
    assume a = g_aimod_snap[i]
    if a.eid==unit.eid || a.effTeam!=team || !a.isGround || a.isPlayer || !a.aiEnabled || aimod_xz_dist_sq(a.pos,unit.pos)>14400.0
      continue
    let other = aimod_find_slot(a.eid)
    if other<0 || !!g_aimod_states[other].currentTargetEid
      continue
    assume l = g_aimod_states[other].wcLife
    if wc_ready(l,wc_epoch,now)
      l.mg.reportAt = now
      l.mg.sector = area
      l.mg.assistUntil = now+5.0

[never_inline]
def private wc_contact_tick(var unit : Unit?; slot,team : int; victim : EntityId; now,dt,frame : float)
  assume st = g_aimod_states[slot]
  assume l = st.wcLife
  assume mg = l.mg
  if now<mg.think || st.fireLastShotFrame==frame
    return
  let previous = mg.think
  mg.think = now+0.080
  wc_cue(unit,team,slot,now)
  let recent = (victim==st.engagedTargetEid && now>=st.engagedTargetAt && now-st.engagedTargetAt<=0.24)
  if (!victim || !recent || st.reactionTarget!=victim || now<st.reactionReadyAt || now-st.reactionSeenAt>0.22 ||
      !st.contactGround || !aimod_has_recent_target_fix(slot,victim,now) ||
      aimod_xz_dist_sq(st.lastKnownTargetPos,unit.pos)>32400.0)
    wc_cancel_burst(mg,now)
    return
  let target = get_unit_by_eid(victim)
  if (target==null || victim==unit.eid || !target.isAlive || target.isDelayed || target.isLoading ||
      aimod_unit_effective_team(get_int(victim,"team") ?? 0,target)!=3-team)
    wc_cancel_burst(mg,now)
    return
  let gm = as_gm(target)
  if gm==null
    wc_cancel_burst(mg,now)
    return
  let center = target.unitTm*target.boundingBox.center
  let eye = unit.pos+float3(0.0,1.85,0.0)
  let dist = length(center-eye)
  if wc046_blocked(slot,unit.eid,victim,eye,center,now)
    wc_cancel_burst(mg,now)
    return
  if !(dist>=6.0 && dist<=180.0) || !aimod_is_finite_v3(center) || ground_ai_surface_depth(unit.eid,victim,eye,center)<=0.0
    wc_cancel_burst(mg,now)
    return
  if l.duel.foe!=uint(victim)
    wc_stats.marks++
  wc_equipment(unit,l.kit)
  wc_contact(l.duel,uint(victim),eye,center,now)
  if dist>155.0 || l.duel.action!=0 || g_udk_peeks[slot].active || st.retreatUntil>now || wf_bot[slot].duckUntil>now
    wc_cancel_burst(mg,now)
    return
  let loading = aimod_primary_gun_reloading(unit,now)
  let key = wc_mix(wc_seed ^ uint(unit.eid) ^ (uint(victim)*17u))
  let mode = wc_burst(mg,uint(victim),now,dist,now-st.lastShotFiredAt>=0.10,true,loading,key)
  if mode==0
    return
  mg.think = now+0.035
  var point = center
  var track = mode==WC_TRACK
  if track
    let half = (gm.bodyBoundingBox.boxMax-gm.bodyBoundingBox.boxMin)*0.5
    let mid = (gm.bodyBoundingBox.boxMax+gm.bodyBoundingBox.boxMin)*0.5
    let offset = unit.pos-target.pos
    let front = dot(offset,target.unitTm[0])>=0.0 ? 1.0 : -1.0
    let side = dot(offset,target.unitTm[2])
    let sideSign = abs(side)>0.30*dist ? (side>0.0 ? 1.0 : -1.0) : mg.side
    let desired = target.unitTm*(mid+float3(front*half.x*0.69,-half.y*0.69,sideSign*half.z*0.91))
    if aimod_is_finite_v3(desired) && ground_ai_surface_depth(unit.eid,victim,eye,desired)>0.0
      point = desired
    else
      track = false
  wc_slew_mg(unit,l.kit,point,previous<0.0 ? dt : min(0.08,now-previous+0.035))
  if wc_request_mg(unit,target,team,point,track,dt,frame,mg)
    wc_round(mg,now)
    wc_stats.mg++
    if track
      wc_stats.track++

[es(tag=server, after=aimod_ground_firecontrol_pid_es, REQUIRE=openwt_ground_bot_physics)]
def wc_auxiliary_es(act : UpdateStageInfoAct; eid : EntityId; var unit__ref : UnitRef&; team : int;
                    unit__missionName : string; openwt_ai__enabled, task_speed__ordinary, openwt_ai__antiAir, openwt_ai__servicing : bool;
                    openwt_ai__target : EntityId; var openwt_ai__think : float&)
  if (wc_epoch==0u || wc_frameAt!=act.curTime || !openwt_ai__enabled || !task_speed__ordinary ||
      openwt_ai__antiAir || openwt_ai__servicing || act.dt<=0.0)
    return
  let slot = aimod_find_slot(eid)
  if slot<0
    return
  let now = float(get_app().usefulTotalTime)
  assume l = g_aimod_states[slot].wcLife
  if !wc_ready(l,wc_epoch,now)
    return
  var u = unit__ref.unit
  if (u==null || u.isHumanPlayer || aimod_is_player_actor(u,unit__missionName) || !u.isAlive || u.isDelayed ||
      u.isLoading || u.weap==null || as_gm(u)==null)
    return
  let side = aimod_unit_effective_team(team,u)
  if side!=1 && side!=2
    return
  if !openwt_ai__target
    if wc212_glance(slot,side,uint(eid),now,u)
      openwt_ai__think = min(openwt_ai__think,0.045)
    if now-l.mg.reportAt<=0.35
      openwt_ai__think = min(openwt_ai__think,0.025)
      l.mg.reportAt = -100.0
    wc_cancel_burst(l.mg,now)
    return
  wc_contact_tick(u,slot,side,openwt_ai__target,now,act.dt,act.curTime)

