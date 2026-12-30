def private wc_cap_site(center : float3; radius,halfWidth : float; var pos : float3&) : bool
  let room = max(1.0,radius-halfWidth-2.5)
  let requested = pos
  var landed = requested
  if v23_grid_project(requested,min(10.0,room),landed) && length_sq(center.xz-landed.xz)<room*room
    pos = landed
    return true
  if v23_grid_project(center,room,landed) && length_sq(center.xz-landed.xz)<room*room
    pos = landed
    return true
  // Very small caps can have a building at their center. Only consider an edge
  // when the vehicle center remains inside and both lateral clearance probes fit.
  if radius>=7.0 && radius<=16.0 && v23_grid_project(center,radius-0.5,landed)
    let to = center-landed
    let dist = length(to.xz)
    if (dist>0.1 && dist<=radius-0.5 && abs(to.y)<2.5 &&
        wc_width_ok(landed,float3(to.x,0.0,to.z)/dist,halfWidth))
      pos = landed
      return true
    for j in range(8)
      let angle = float(j)*0.78539816
      let dir = float3(cos(angle),0.0,sin(angle))
      let sample = center+dir*(radius-0.6)
      if (v23_grid_project(sample,2.0,landed) && length_sq(landed.xz-center.xz)<(radius-0.5)*(radius-0.5) &&
          abs(landed.y-center.y)<2.5 && wc_width_ok(landed,dir,halfWidth))
        pos = landed
        return true
  return false
// One proposal per scheduler grant, no private navmesh and no forced position changes.
// Native v23 can clip its funnel at 24 points. Continue only from a real endpoint.
// 0 = reject, 1 = end reached, 2 = prefix only. Never bridge an unknown gap.
def private wc_segment(a,b : float3; var path : V23GridPath&; first : bool) : int
  if !v23_grid_find(a,b,path) || path.count < 2
    return 0
  if length_sq(path.points[0].xz-a.xz) > 144.0
    return 0
  let last = path.points[path.count-1]
  if length_sq(last.xz-b.xz)<=144.0
    return 1
  // A building can force the first prefix briefly away from the objective.
  // Subsequent prefixes must reduce the remaining distance and the overall ratio is still capped.
  let direct = length(a.xz-b.xz)
  let slack = first ? min(45.0,direct*0.07) : -8.0
  if path.count!=V23_GRID_MAX_PATH || length(last.xz-a.xz)<12.0 || length(last.xz-b.xz)>=direct+slack
    return 0
  return 2

[never_inline]
def private wc_length(a,b : float3) : float
  var path = V23GridPath()
  var span = 0.0
  var start = a
  for part in range(3)
    let state = wc_segment(start,b,path,part==0)
    if state==0
      return -1.0
    span += length(start.xz-path.points[0].xz)
    for i in range(1,path.count)
      span += length(path.points[i].xz-path.points[i-1].xz)
    start = path.points[path.count-1]
    if state==1
      return span+length(start.xz-b.xz)
  return -1.0

def private wc_width_ok(pos, axis : float3; halfWidth : float) : bool
  let right = float3(-axis.z,0.0,axis.x)*max(1.0,halfWidth)
  for i in range(2)
    let probe = i==0 ? pos+right : pos-right
    var test = probe
    if !v23_grid_project(probe,2.0,test) || length_sq(test.xz-probe.xz)>0.49 || abs(test.y-probe.y)>1.5
      return false
  return true

// The old waypoint may not be reused on a different assignment, even at the same cap.
[never_inline]
def private wc210_corridor(unit : Unit const?; ctx : AiModNavCtx const&; a,b:float3) : bool
  var start = a
  var path = V23GridPath()
  for part in range(3)
    let state = wc_segment(start,b,path,part==0)
    if state==0
      return false
    var last = start
    for i in range(path.count+1)
      var edge = b
      if i<path.count
        edge = path.points[i]
      elif state!=1
        break
      let steps = max(1,int(ceil(length(edge.xz-last.xz)/25.0)))
      if steps>180
        return false
      for j in range(steps)
        let sample = last+(edge-last)*(float(j+1)/float(steps))
        if !das_is_in_battle_area(sample,true,unit.army,0.0,false,false) || aimod_in_enemy_spawn_zone(sample,unit.army,ctx.myEffTeam,ctx.enemySpawnPos,20.0)
          return false
      last = edge
    if state==1
      return true
    start = path.points[path.count-1]
  return false

[never_inline]
def private wc210_watch(unit : Unit const?; ctx : AiModNavCtx const&; var road:WcRoad&) : bool
  if road.state!=1
    return false
  if !wc_road_active(road,ctx.now,ctx.myPos,ctx.destination)
    return false
  if ctx.now<road.auditAt
    return true
  road.auditAt = ctx.now+2.25
  if !das_is_in_battle_area(ctx.myPos,true,unit.army,0.0,false,false)
    return false
  let gap = length(ctx.myPos.xz-road.start.xz)
  let span = length(road.finalPos.xz-road.start.xz)
  if gap>span+55.0
    return false
  let direct = wc_length(ctx.myPos,ctx.destination)
  if direct<=0.0
    return false
  // A necessary bridge detour can temporarily increase Euclidean distance.
  // Track remaining navigable length, not just range to the via.
  if direct+8.0<road.bestPath
    road.bestPath = direct
    road.advancedAt = ctx.now
  let tolerance = min(80.0,max(28.0,0.10*span))
  return direct<=road.bestPath+tolerance && ctx.now-road.advancedAt<=13.0

[never_inline]
def private wc_road_test(unit : Unit const?; ctx : AiModNavCtx const&; requested : float3; var via : float3&) : bool
  if !v23_grid_project(requested,23.0,via) || length_sq(via.xz-requested.xz)>484.0
    return false
  let before = via
  if (!wf_project_nav(unit,ctx,before,via) || abs(before.y-via.y)>2.5 || !aimod_far_from_spawn_pads(via,40.0) ||
      !wc_width_ok(via,aimod_xz_normalize(via-ctx.myPos,ctx.myFwd),ctx.halfWidth))
    return false
  let a = wc_length(ctx.myPos,via)
  if a <= 38.0 || length_sq(via.xz-ctx.myPos.xz)<24.0*24.0 || dot(via.xz-ctx.myPos.xz,ctx.destination.xz-ctx.myPos.xz)<=0.0
    return false
  let b = wc_length(via,ctx.destination)
  if b <= 52.0
    return false
  let direct = wc_length(ctx.myPos,ctx.destination)
  assume life = g_aimod_states[ctx.slot].wcLife
  if !wc210_detour(life.duty,a+b,direct,length(ctx.destination.xz-ctx.myPos.xz))
    return false
  if !wc210_corridor(unit,ctx,ctx.myPos,via) || !wc210_corridor(unit,ctx,via,ctx.destination)
    return false
  life.road.bestPath = direct
  return true

// If a building or river blocks all three straight-line proposals, use the
// native corridor itself to place the last proposal. Offset locally, then run
// exactly the same width, connectivity and detour checks as every other proposal.
[never_inline]
def private wc_from_corridor(a,b : float3; r : WcRoad const&; fallback : float3) : float3
  var path = V23GridPath()
  if wc_segment(a,b,path,true)==0
    return fallback
  let span = length(a.xz-b.xz)
  var left = span*(0.29+0.28*wc_factor(r.key+28u))
  let side = r.band<0 ? -1.0 : 1.0
  let shift = min(span*0.15,69.0)*side*(0.30+0.17*float(abs(r.band)))
  for i in range(1,path.count)
    let start = path.points[i-1]
    let v = path.points[i]-start
    let width = length(v.xz)
    if width>0.1 && left<=width
      return start + v*(left/width)+float3(-v.z,0.0,v.x)*(shift/width)
    left -= width
  return fallback

[never_inline]
def private wc_choose_road(unit : Unit const?; ctx : AiModNavCtx const&; var result : float3&) : bool
  let slot = ctx.slot
  assume s = g_aimod_states[slot]
  assume r = s.wcLife.road
  if (wc_epoch == 0u || unit == null || !wc_commanded(slot,ctx.now) || r.goal != ctx.curGoal ||
      !s.spawnCleared || !v23_grid_is_ready() || ctx.isAntiAir || ctx.retreating || ctx.activeBreakaway ||
      g_udk_peek_active[slot] || s.wcLife.duel.action != 0 || s.retreatUntil > ctx.now ||
      wf_recovering(slot,ctx.now) || g_udk_escape_attempts[slot] != 0 || ctx.now < g_udk_lane_reroute_until[slot] ||
      (ctx.now-s.lastVisibleEnemyAt < 3.0 && s.lastVisibleEnemyDist < 220.0))
    return false
  result = ctx.destination
  if (r.band == 0 && r.hint==float3(0.0)) || r.state == 2
    return true
  if r.state==1
    if wc210_watch(unit,ctx,r)
      result = r.via
      return true
    r.state = 2
    g_udk_ref_expire[slot] = 0.0
    wc_stats.released++
    return true
  if r.state == 2 || ctx.remaining <= 170.0 || ctx.now < r.retryAt || ctx.now < wc_routeAfter
    return true
  wc_routeAfter = ctx.now+0.055
  var requested = wc_waypoint(ctx.myPos,ctx.destination,r)
  if r.failures==0 && r.hint!=float3(0.0) && length_sq(s.wcLife.openingPos.xz-ctx.myPos.xz)<180.0*180.0
    requested = r.hint
  elif s.wcLife.duty==WC_CAPTURE
    r.state = 2
    return true
  if r.failures==3
    requested = wc_from_corridor(ctx.myPos,ctx.destination,r,requested)
  var candidate = requested
  if !wc_road_test(unit,ctx,requested,candidate)
    r.failures++
    wc_stats.rejected++
    r.retryAt = ctx.now+1.0
    if s.wcLife.duty==WC_CAPTURE || r.failures >= 4
      r.state = 2
    return true
  wc_stats.roads++
  r.state = 1
  if requested==r.hint
    wc_stats.guides++
  r.start = ctx.myPos
  r.advancedAt = ctx.now
  r.auditAt = ctx.now+2.25
  r.finalPos = ctx.destination
  r.via = candidate
  r.bestRange = length(candidate.xz-ctx.myPos.xz)
  r.progressAt = ctx.now
  r.expires = ctx.now+clamp(1.8*r.bestRange/max(4.0,ctx.cruise)+8.0,24.0,100.0)
  result = candidate
  return true

