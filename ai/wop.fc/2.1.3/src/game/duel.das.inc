// Close movement borrows the existing short peek driver. Never synthesize an enemy fix.
[never_inline]
def private wc_walk_clear(unit : Unit const?; ctx : AiModNavCtx const&; point : float3) : bool
  let delta = point-ctx.myPos
  let dist = length(delta.xz)
  if (dist>17.0 || abs(delta.y)>max(1.0,dist*0.32) || !wf_safe(unit,ctx,point) ||
      !v23_grid_is_ready() || !aimod_navmesh_goal_reachable(ctx.myPos,point) ||
      aimod_solid_wall_blocked(ctx.myPos,point,ctx.halfWidth,dist+0.6))
    return false
  for i in range(g_aimod_snap_count)
    assume s = g_aimod_snap[i]
    if s.eid==ctx.eid || !s.isGround || s.effTeam!=ctx.myEffTeam
      continue
    let t = clamp(dot(s.pos-ctx.myPos,delta)/max(0.1,length_sq(delta)),0.0,1.0)
    let r = ctx.halfWidth + s.halfWidth + 1.2
    if aimod_xz_dist_sq(ctx.myPos+t*delta,s.pos)<r*r
      return false
  return true

[never_inline]
def private wc_corner(unit : Unit const?; ctx : AiModNavCtx const&; var d : WcDuel&; key : uint) : bool
  // A real occluding corner, a short traversable retreat and a clear view from the advanced spot are mandatory.
  let pos = ctx.myPos
  let to = aimod_xz_normalize(d.fix-pos,ctx.myFwd)
  let eye = pos+float3(0.0,1.75,0.0)
  if !aimod_solid_wall_blocked(pos,d.fix,0.4,13.0) || aimod_has_high_los(eye,d.fix) || rayhit_smoke_occluders(eye,d.fix)
    return false
  let span = clamp(ctx.halfWidth*2.4+1.1,4.0,7.0)
  let lateral = float3(-to.z,0.0,to.x)
  let first = (key & 1u)==0u ? 1.0 : -1.0
  for k in range(2)
    let signSide = k==0 ? first : -first
    let cand = pos+lateral*(signSide*span)+to*1.5
    var p = cand
    if !wf_project_nav(unit,ctx,cand,p) || aimod_xz_dist_sq(p,cand)>3.24 || !wc_walk_clear(unit,ctx,p)
      continue
    if !aimod_has_high_los(p+float3(0.0,1.75,0.0),d.fix) || !aimod_navmesh_goal_reachable(p,pos)
      continue
    wc_probe_start(d,pos,p,ctx.now,key)
    return true
  return false

[never_inline]
def private wc_seek_cover(unit : Unit const?; ctx : AiModNavCtx const&; var d : WcDuel&) : bool
  for k in range(2)
    let cand = ctx.myPos-ctx.myFwd*(k==0 ? 6.5 : 11.0)
    var p = cand
    if !wf_project_nav(unit,ctx,cand,p) || !wc_clear(unit,ctx,p) || !wc_walk_clear(unit,ctx,p)
      continue
    if aimod_has_high_los(p+float3(0.0,1.45,0.0),d.fix)
      continue
    d.action = WC_DUCK
    d.home = p
    d.started = ctx.now
    d.deadline = ctx.now+3.5
    d.retryAt = ctx.now+8.0
    d.counter = false
    return true
  return false

[never_inline]
def private wc_duel(var unit : Unit?; ctx : AiModNavCtx const&; caps : AiModNavCaps const&;
                    target : EntityId; visible : bool; var think : float&; var wp : float3&) : int
  let slot = ctx.slot
  let now = ctx.now
  assume st = g_aimod_states[slot]
  assume l = st.wcLife
  assume d = l.duel
  if wc_epoch==0u || !wc_ready(l,wc_epoch,now) || d.foe==0u
    return 0
  if (ctx.isAntiAir || ctx.retreating || ctx.gunDead || ctx.navLockedOut || st.needHullAimAssist ||
      caps.insideZone || aimod_nav_is_capturing(ctx,caps) || g_udk_peeks[slot].active || wf_bot[slot].duckUntil>now ||
      wf_recovering(slot,now) || (!!target && uint(target)!=d.foe) || st.profile.hasLimitedTurret)
    if d.action!=0
      wc_abort(d,now)
    return 0
  let hasVisual = visible && !!target && uint(target)==d.foe && now-d.seen<0.25
  let dist = length(d.fix.xz-ctx.myPos.xz)
  let hit = now-st.lastDamageAt<1.6
  let shot = max(st.lastShotFiredAt,st.pid.lastShotAt)
  let loading = aimod_primary_gun_reloading(unit,now)
  let previous = d.action
  if previous==0
    if now<d.checkAt || now-d.seen>3.1 || dist<22.0 || dist>170.0 || ctx.speed>4.0
      return 0
    let key = wc_mix(wc_seed ^ uint(ctx.eid) ^ d.foe ^ uint(max(0.0,d.seen)*0.25))
    let bait = !hit && !loading && !hasVisual && wc_bait_chance(d,l.kit,now,dist,ctx.speed,key)
    d.checkAt = now+0.55
    if loading && hasVisual && now-shot<2.2 && now>=d.retryAt && !st.profile.isAutocannon
      if wc_seek_cover(unit,ctx,d)
        wc_stats.ducks++
    elif bait && !st.profile.isAutocannon
      if wc_corner(unit,ctx,d,key)
        wc_stats.probes++
    if d.action==0
      return 0
  else
    wc_step(d,now,ctx.myPos,hit,shot>=d.started,loading,hasVisual)
    if d.action==0
      g_udk_ref_expire[slot] = 0.0
      return 0
    if d.action==WC_REPLY && previous!=WC_REPLY
      wc_stats.replies++
  if d.action!=previous
    g_udk_ref_expire[slot] = 0.0
    aimod_clear_via(slot)
    wc_revoke(l)
  think = 0.16
  if d.action==WC_WAIT || (d.action==WC_REPLY && aimod_xz_dist_sq(d.outPos,ctx.myPos)<2.25)
    wp = ctx.myPos
    aimod_commit_move_cmd(unit,slot,ctx.myPos,0.0,true,AIMOD_NAV_SRC_HOLD,AIMOD_HOLD_COMBAT_AIM,now)
    return 2
  var point = d.action==WC_REPLY ? d.outPos : d.home
  if d.action==WC_TEST
    point = d.home+(d.outPos-d.home)*0.70
  if !wc_walk_clear(unit,ctx,point)
    wc_abort(d,now)
    g_udk_ref_expire[slot] = 0.0
    return 0
  g_udk_peek_active[slot] = true
  g_udk_peek_target[slot] = point
  g_udk_peek_speed_scale[slot] = d.action==WC_TEST ? 0.36 : 0.66
  return 1

[never_inline]
def private wc045_stance_ok(u : Unit const?; ctx : AiModNavCtx const&; caps : AiModNavCaps const&) : bool
  assume st = g_aimod_states[ctx.slot]
  assume life = st.wcLife
  assume target = g_udk_phys_targets[ctx.slot]
  if (u==null || !st.servoLimitsReady || !(st.servoLimits.y-st.servoLimits.x>=359.0) ||
      st.profile.hasLimitedTurret || st.profile.isWheeled || st.needHullAimAssist ||
      (st.pivotActive && target.valid && target.pivotInPlace && target.useTargetYaw && ctx.now<=target.expireAt) ||
      !g_udk_phys_caps[ctx.slot].isTracked || !g_udk_phys_caps[ctx.slot].canPivot ||
      ctx.gunDead || ctx.retreating || ctx.isShooting || ctx.speed>0.65 || caps.insideZone ||
      ctx.aliveCrew<3 || ctx.engReady<0.95 || life.guardSlip || life.safety!=WC_OK ||
      st.retreatUntil>ctx.now || !life.kit.ready || life.kit.pointed ||
      !(life.kit.front>=70.0 && life.kit.flank>=30.0) || ctx.era>=2 ||
      ctx.now-st.lastVisualTargetAt<0.0 || ctx.now-st.lastVisualTargetAt>0.45 ||
      st.lastVisualTargetEid==INVALID_ENTITY_ID || st.lastVisualTargetEid!=st.lastDamageAttacker ||
      !wc_guard_mobile(ctx) || !wc_guard_room(ctx,ctx.myPos))
    return false
  let delta = st.lastVisualTargetPos-ctx.myPos
  let distance = length(delta)
  if !(distance>=500.0 && distance<1650.0) || !aimod_is_finite_v3(delta)
    return false
  let axis = aimod_xz_normalize(delta,ctx.myFwd)
  return dot(axis,ctx.myFwd)>=0.90 && wc045_exposure(u,st.lastVisualTargetPos)==1

[never_inline]
def private wc045_heading(u : Unit const?; ctx : AiModNavCtx const&; caps : AiModNavCaps const&; foe : EntityId; var yaw : float&) : bool
  assume s = g_aimod_states[ctx.slot]
  assume l = s.wcLife
  assume t = g_udk_phys_targets[ctx.slot]
  let age = ctx.now-l.guardHit
  if (u==null || wc_epoch==0u || l.epoch!=wc_epoch || l.guardHit<0.0 || age<0.0 || age>1.8 ||
      !t.valid || !t.halt || t.targetSpeedMps>0.05 || t.expireAt<=ctx.now || s.pivotActive ||
      ctx.navLockedOut || ctx.retreating || ctx.gunDead || ctx.isShooting || ctx.isAntiAir ||
      s.lastVisualTargetEid!=foe || foe==INVALID_ENTITY_ID || l.duel.action!=0 ||
      g_udk_peeks[ctx.slot].active || wf_bot[ctx.slot].duckUntil>ctx.now ||
      wf_bot[ctx.slot].orderUntil>ctx.now || wf_bot[ctx.slot].nextPosture>ctx.now ||
      ctx.speed>0.65 || !s.servoLimitsReady || s.servoLimits.y-s.servoLimits.x<359.0 ||
      !aimod_primary_gun_reloading(u,ctx.now))
    return false
  wc_equipment(u,l.kit)
  if !wc045_stance_ok(u,ctx,caps) || !wf_open_clearance(ctx.myPos)
    return false
  let dir = aimod_xz_normalize(s.lastVisualTargetPos-ctx.myPos,ctx.myFwd)
  let offset = dir.x*ctx.myFwd.z-dir.z*ctx.myFwd.x
  let angle = wc_pose(l.duel,l.kit,ctx.sideSign,offset,ctx.era,ctx.now)
  let face = aimod_rotate_xz(dir,angle)
  if abs(angle)<0.115 || dot(face,ctx.myFwd)>0.994 || dot(face,ctx.myFwd)<0.88
    return false
  let side = float3(-face.z,0.0,face.x)
  for i in range(4)
    let edge = ctx.myPos+face*(i<2 ? ctx.halfLength : -ctx.halfLength)+side*(i%2==0 ? ctx.halfWidth : -ctx.halfWidth)
    var ground = edge
    if (!aimod_snap_to_ground(edge,ctx.myPos.y,ground) || abs(ground.y-ctx.myPos.y)>0.95 ||
        !das_is_in_battle_area(ground,true,u.army,0.0,false,false) ||
        aimod_in_enemy_spawn_zone(ground,u.army,ctx.myEffTeam,ctx.enemySpawnPos,28.0) ||
        aimod_solid_wall_blocked(ctx.myPos,ground,0.45,length(ground-ctx.myPos)+0.45))
      return false
  yaw = atan2(face.z,face.x)
  return true

def private wc_stance(ctx : AiModNavCtx const&; caps : AiModNavCaps const&; target : EntityId; dir : float3; var desired : float3&) : bool
  let i = ctx.slot
  assume s = g_aimod_states[i]
  assume l = s.wcLife
  if (wc_epoch==0u || !wc_ready(l,wc_epoch,ctx.now) || !l.kit.ready || l.duel.foe!=uint(target) ||
      ctx.now-l.duel.seen>0.28 || ctx.navTargetDist>175.0 || ctx.speed>2.2 || caps.insideZone ||
      ctx.navLockedOut || ctx.retreating || ctx.isShooting || ctx.gunDead || s.profile.hasLimitedTurret ||
      s.profile.isWheeled || !aimod_slot_uses_route_b(i) || !g_udk_phys_caps[i].canPivot || wf_recovering(i,ctx.now))
    return false
  let offset = dir.x*ctx.myFwd.z-dir.z*ctx.myFwd.x
  let angle = wc_pose(l.duel,l.kit,ctx.sideSign,offset,ctx.era,ctx.now)
  if l.kit.front<=0.0 || l.kit.flank<=0.0
    return false
  var proposed = aimod_rotate_xz(dir,angle)
  // A second *observed* bearing can cancel a turn that would open our side.
  if s.lastVisualTargetEid!=target && ctx.now-s.lastVisualTargetAt<1.8 && s.lastVisualTargetPos!=float3(0.0)
    let other = aimod_xz_normalize(s.lastVisualTargetPos-ctx.myPos,dir)
    if dot(other,dir)<0.84 && dot(proposed,other)<dot(dir,other)
      proposed = dir
  if dot(ctx.myFwd,proposed)<0.68 || !wf_open_clearance(ctx.myPos)
    return false
  let radius = ctx.halfLength+0.45
  if (aimod_solid_wall_blocked(ctx.myPos,ctx.myPos+proposed*radius,ctx.halfWidth,radius) ||
      aimod_solid_wall_blocked(ctx.myPos,ctx.myPos-proposed*radius,ctx.halfWidth,radius))
    return false
  for j in range(g_aimod_snap_count)
    assume near = g_aimod_snap[j]
    if near.eid==ctx.eid || !near.isGround || near.effTeam!=ctx.myEffTeam
      continue
    let safe = radius + near.halfLength
    if aimod_xz_dist_sq(near.pos,ctx.myPos)<safe*safe
      return false
  desired = proposed
  return true

