// Long range movement only. A crest is usable only if the gun can clear it,
// lower hull is screened and the same vehicle can back down safely.
[never_inline]
def private wc210_elevation(dir : float3; p : float3; fix : float3; limits : float4; barrel,base : float) : bool
  let ray = fix-(p+float3(0.0,barrel,0.0))
  let span = length(ray.xz)
  if !(span>=180.0 && span<=1350.0 && limits.z<= -8.5 && limits.z>= -30.0 && limits.w>limits.z && barrel>=1.25 && barrel<=3.5)
    return false
  if dot(dir.xz,ray.xz)<0.92*span
    return false
  let extent = clamp(base*0.66,1.4,2.6)
  let a = p+dir*extent
  let b = p-dir*extent
  var front = a
  var back = b
  if !aimod_snap_to_ground(a,p.y,front) || !aimod_snap_to_ground(b,p.y,back)
    return false
  let incline = atan2(front.y-back.y,2.0*extent)
  let aim = atan2(ray.y,span)-incline
  // Do not infer ridge use on level ground or spend the last degree of depression.
  return incline>0.018 && incline<0.28 && aim>=deg_to_rad(limits.z+1.0) && aim<deg_to_rad(limits.w-1.0)

[never_inline]
def private wc210_screen(origin,fix : float3) : bool
  let delta = fix-origin
  let span = length(delta)
  if span<160.0
    return false
  let wcRayDir = delta/span
  return rayhit_normalized(origin,wcRayDir,42.0,ETF_LMESH | ETF_HEIGHTMAP | ETF_RI | ETF_RI_PHYS | ETF_STRUCTURES,-1)

[never_inline]
def private wc210_window(unit:Unit const?; ctx:AiModNavCtx const&; point,fix:float3; height:float) : bool
  let eye = point+float3(0.0,height,0.0)
  if !wc210_elevation(ctx.myFwd,point,fix,aimod_primary_limits(ctx.slot,unit),height,ctx.halfLength)
    return false
  return (wc210_screen(point+float3(0.0,0.85,0.0),fix) && !wc210_screen(eye,fix) &&
    aimod_has_high_los(eye,fix) && !rayhit_smoke_occluders(eye,fix))

[never_inline]
def private wc210_find_window(unit : Unit const?; ctx : AiModNavCtx const&; var r:WcCrest&) : bool
  var barrel = float3(0.0)
  var axis = float3(0.0)
  var down = false
  if !aimod_primary_gun_info_3d(unit,axis,barrel,down) || down || dot(axis,ctx.myFwd)<0.86
    return false
  let pos = ctx.myPos
  let h = barrel.y-pos.y
  for distance in fixed_array(0.0,2.8,4.5)
    let requested = pos+ctx.myFwd*distance
    var p = requested
    if !wf_project_nav(unit,ctx,requested,p) || length_sq(p.xz-requested.xz)>0.49 || !wc210_window(unit,ctx,p,r.fix,h)
      continue
    if distance>0.0 && (!wc_walk_clear(unit,ctx,p) || !aimod_navmesh_goal_reachable(p,pos) || !wc_guard_room(ctx,p))
      continue
    for step in fixed_array(4.0,6.5)
      let raw = pos-ctx.myFwd*step
      var low = raw
      if !wf_project_nav(unit,ctx,raw,low) || aimod_xz_dist_sq(raw,low)>0.49 || length_sq(p.xz-low.xz)>121.0
        continue
      if !wc_guard_path(unit,ctx,low) || !aimod_navmesh_goal_reachable(low,p)
        continue
      if !wc210_screen(low+float3(0.0,h,0.0),r.fix) || p.y-low.y<0.20
        continue
      r.high = p
      r.home = low
      r.height = h
      return true
  return false

def private wc210_drop(slot:int; now:float)
  assume state = g_aimod_states[slot].wcLife.crest
  state.phase = 0
  state.checkAt = now+4.0
  g_udk_ref_expire[slot] = 0.0
  g_udk_peek_active[slot] = false

// Stages: 1 approach a checked window, 2 brief exposure, 3 reverse, 4 reload in cover.
// This function never sets a fire target or issues a shot.
[never_inline]
def private wc210_crest(var unit : Unit?; ctx:AiModNavCtx const&; caps:AiModNavCaps const&;
                        target:EntityId; visible:bool; var think:float&; var wp:float3&) : int
  let now = ctx.now
  let slot = ctx.slot
  assume st = g_aimod_states[slot]
  assume l = st.wcLife
  assume r = l.crest
  let observing = visible && !!target && target==st.lastVisualTargetEid && st.lastVisualTargetAt<=now && now-st.lastVisualTargetAt<=0.5
  if r.phase==0 && (!observing || now<r.checkAt || ctx.speed>3.2 || ctx.navTargetDist<180.0 || ctx.navTargetDist>1350.0)
    return 0
  if (!wc_ready(l,wc_epoch,now) || ctx.gunDead || ctx.isAntiAir || ctx.navLockedOut || ctx.retreating ||
      l.duty==WC_CAPTURE || l.supportUntil>now || l.duel.action!=0 || g_udk_peeks[slot].active ||
      st.profile.hasLimitedTurret || st.profile.isAutocannon || st.needHullAimAssist ||
      caps.insideZone || aimod_nav_is_capturing(ctx,caps) || st.retreatUntil>now || wf_bot[slot].duckUntil>now ||
      now-l.guardHit<1.6 || !v23_grid_is_ready() || unit==null || unit.isReadyToDie ||
      (r.phase!=0 && (now>r.deadline || now-r.seen>9.0 || (!!target && uint(target)!=r.foe))) )
    if r.phase!=0
      wc210_drop(slot,now)
    return 0
  let fired = max(st.lastShotFiredAt,st.pid.lastShotAt)
  let loading = aimod_primary_gun_reloading(unit,now)
  if r.phase==0
    r.checkAt = now+1.1
    if !wc_guard_mobile(ctx) || loading || !aimod_is_finite_v3(st.lastVisualTargetPos)
      return 0
    r.fix = st.lastVisualTargetPos
    if !wc210_find_window(unit,ctx,r)
      return 0
    r.foe = uint(target)
    r.seen = st.lastVisualTargetAt
    r.start = now
    r.deadline = now+3.6
    r.phase = 1
    wc_revoke(l)
    g_udk_ref_expire[slot] = 0.0
    aimod_clear_via(slot)
    wc_stats.crests++
  if observing
    if aimod_xz_dist_sq(st.lastVisualTargetPos,r.fix)>28.0*28.0
      wc210_drop(slot,now)
      return 0
    r.seen = st.lastVisualTargetAt
    r.fix = st.lastVisualTargetPos
  let firedHere = fired>=r.start && fired<=now
  if (r.phase==1 || r.phase==2) && (firedHere || loading || now-max(r.seen,r.start)>2.2)
    r.phase = 3
    r.deadline = now+4.6
    wc_stats.withdrawals++
  think = 0.14
  if r.phase==1
    if aimod_xz_dist_sq(ctx.myPos,r.high)<1.44
      r.phase = 2
      r.deadline = now+2.7
    else
      if (!wc_guard_mobile(ctx) || !wc_walk_clear(unit,ctx,r.high) || !wc_guard_room(ctx,r.high) ||
          !wc210_window(unit,ctx,r.high,r.fix,r.height))
        wc210_drop(slot,now)
        return 0
      g_udk_peek_active[slot] = true
      g_udk_peek_target[slot] = r.high
      g_udk_peek_speed_scale[slot] = 0.35
      return 1
  if r.phase==3 && ctx.isShooting && firedHere && now-fired<0.5
    wp = ctx.myPos
    aimod_commit_move_cmd(unit,slot,wp,0.0,true,AIMOD_NAV_SRC_HOLD,AIMOD_HOLD_COMBAT_AIM,now)
    return 2
  if r.phase==3
    let remaining = length(r.home.xz-ctx.myPos.xz)
    if remaining<1.4
      r.phase = 4
      r.deadline = now+6.5
    else
      if !wc_guard_mobile(ctx) || !wc_guard_path(unit,ctx,r.home)
        wc210_drop(slot,now)
        return 0
      assume drive = g_udk_phys_targets[slot]
      assume radar = g_udk_rear_radars[slot]
      drive.reverseRequested = true
      drive.pivotInPlace = false
      drive.useTargetYaw = false
      drive.hasEscapeYaw = false
      drive.rearRadarValid = radar.valid
      drive.rearClearM = radar.rearClearCenter
      drive.rearClearLeft = radar.rearClearLeft
      drive.rearClearRight = radar.rearClearRight
      drive.rearBestClearM = radar.rearBestClearM
      drive.rearBestYaw = radar.rearBestYaw
      wp = r.home
      aimod_commit_move_cmd(unit,slot,wp,clamp(remaining*0.6,0.8,2.8),false,AIMOD_NAV_SRC_UDK_R3,AIMOD_HOLD_NONE,now)
      drive.expireAt = now+0.34
      return 2
  if r.phase==4 && !loading
    if !wc_guard_mobile(ctx) || now-r.seen>6.0 || !wc_walk_clear(unit,ctx,r.high) || !wc_guard_room(ctx,r.high) || !wc210_window(unit,ctx,r.high,r.fix,r.height)
      wc210_drop(slot,now)
      return 0
    r.phase = 1
    r.start = now
    r.deadline = now+3.2
    wc_stats.returns++
    g_udk_ref_expire[slot] = 0.0
  wp = ctx.myPos
  aimod_commit_move_cmd(unit,slot,wp,0.0,true,AIMOD_NAV_SRC_HOLD,AIMOD_HOLD_COMBAT_AIM,now)
  return 2

