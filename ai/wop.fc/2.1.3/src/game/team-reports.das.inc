// Observations survive the native on_death/slot cleanup order for a few seconds.
// The observer and victim IDs include generations. Cross-battle memory is rejected.
var private @safe_when_uninitialized wc_intel : WcSight[128]
var private @safe_when_uninitialized wc_net : WcNet[3]
var private wc_intelEpoch = 0u
var private wc_due = -1.0

// GC102-043. Mounted only with the RB commander. A sector has no aim target.
struct Wc212Cover
  actor,epoch : uint = 0u
  side : int = 0
  sector,heading : float3 = float3(0.0)
  readyAt,stopAt,endAt : float = -100.0
  priority : float = 0.0
  sampled : bool = false

var private @safe_when_uninitialized wc212_cover : Wc212Cover[64]
var private @safe_when_uninitialized wc212_scout : WcMark[3]

def private wc212_reset()
  for i in range(64)
    wc212_cover[i] = Wc212Cover()
  for t in range(3)
    wc212_scout[t] = WcMark()

def private wc212_free(slot : int; now : float) : bool
  assume st = g_aimod_states[slot]
  assume life = st.wcLife
  return (wc_ready(life,wc_epoch,now) && st.spawnCleared && st.role!=AIMOD_ROLE_SPAA &&
    !st.pivotActive && (!st.servoLimitsReady || st.servoLimits.y-st.servoLimits.x>=165.0) &&
    !st.currentTargetEid && !st.profile.hasLimitedTurret && !st.needHullAimAssist &&
    life.crest.phase==0 && life.duel.action==0 && !life.guardPivot && !life.guardSlip &&
    now-life.guardHit>2.0 && now-st.lastDamageAt>2.0 && now-st.lastShotFiredAt>1.8 &&
    now-st.lastVisibleEnemyAt>1.1 && st.retreatUntil<=now && !g_udk_peeks[slot].active &&
    wf_bot[slot].duckUntil<=now && wf_bot[slot].pivotUntil<=now && !wf_recovering(slot,now))

// Directions are coarse, not a firing solution. Do not accept a route behind the hull.
def private wc212_axis(slot : int; pos,forward : float3) : float3
  assume s = g_aimod_states[slot]
  var leg = s.lastCarrot
  if leg==float3(0.0) || length_sq(leg.xz-pos.xz)<4.0*4.0
    leg = s.lastDestination
  if leg==float3(0.0) || !aimod_is_finite_v3(leg) || length_sq(leg.xz-pos.xz)<4.0*4.0
    return float3(0.0)
  let d = leg-pos
  let axis = float3(d.x,0.0,d.z)/length(d.xz)
  if dot(axis,forward)<0.14
    return float3(0.0)
  return axis

// Restrict attention to a junction or an exposed approach along this actual leg.
[never_inline]
def private wc212_offer(var best : Wc212Cover&; pos,axis,forward,point : float3; now,stamp,ttl,weight : float)
  let age = now-stamp
  if age<0.0 || age>=ttl-0.16 || !aimod_is_finite_v3(point)
    return
  let d = point-pos
  let along = dot(d,axis)
  let lateral = abs(d.x*axis.z-d.z*axis.x)
  let span = length(d.xz)
  if (!(span>=14.0 && span<=225.0) || along<7.0 || lateral>min(67.0,24.0+0.49*along) || dot(d.xz,forward.xz)<0.20*span)
    return
  let score = weight+1.1*(1.0-age/ttl)+0.65*(1.0-span/225.0)-lateral*0.011
  if score<=best.priority
    return
  let angle = floor(atan2(d.z,d.x)/0.20943951+0.5)*0.20943951
  best.heading = float3(cos(angle),0.0,sin(angle))
  best.sector = point
  best.stopAt = min(stamp+ttl,now+0.55)
  best.priority = score

def private wc212_mark(var best : Wc212Cover&; item : WcMark const&; actor : uint; pos,axis,forward : float3; now : float)
  if item.kind<WC_PING_FIGHT || item.kind>WC_PING_OTHER || item.reporter==actor
    return
  let player = item.kind==WC_PING_PLAYER
  let hot = item.kind==WC_PING_HIT || item.kind==WC_PING_LOSS
  wc212_offer(best,pos,axis,forward,item.pos,now,item.at,player ? 4.2 : 3.0,hot ? 3.1 : player ? 2.7 : 2.3)

[never_inline]
def private wc212_pick(slot,side : int; actor : uint; pos,forward : float3; now : float)
  assume prior = wc212_cover[slot]
  let same = prior.epoch==wc_epoch && prior.actor==actor && prior.side==side
  if same && now>=prior.endAt && now<prior.endAt+2.0
    return
  let axis = wc212_axis(slot,pos,forward)
  if axis==float3(0.0)
    prior.stopAt = -100.0
    return
  var best = Wc212Cover(actor=actor,epoch=wc_epoch,side=side)
  assume net = wc_net[side]
  if net.epoch==wc_epoch
    wc212_mark(best,net.active,actor,pos,axis,forward,now)
    wc212_mark(best,net.previous,actor,pos,axis,forward,now)
    wc212_mark(best,wc212_scout[side],actor,pos,axis,forward,now)
  for i in range(128)
    assume v = wc_intel[i]
    if (v.epoch!=wc_epoch || v.team!=side || v.gone || v.observer==actor || v.observer==0u || v.foe==0u ||
        now<v.seen || now-v.seen>=1.75 || length_sq(v.origin.xz-pos.xz)>180.0*180.0)
      continue
    let foughtAt = max(v.hit,max(v.shot,v.resisted))
    let fighting = foughtAt<=now && now-foughtAt<=2.2 && foughtAt>=v.first
    if !fighting && (v.checks<2 || v.seen-v.first<0.20)
      continue
    let closeBy = length_sq(v.origin.xz-pos.xz)<100.0*100.0
    wc212_offer(best,pos,axis,forward,v.at,now,v.seen,1.75,(fighting ? 3.6 : 1.8)+(closeBy ? 0.45 : 0.0))
  if best.priority<=0.0
    prior.stopAt = -100.0
    return
  // Include an existing relief order in the two-car local budget.
  let reserving = (net.helper!=0u && net.helper!=actor && now>=net.active.at && now-net.active.at<16.0 &&
    length_sq(net.active.pos.xz-best.sector.xz)<82.0*82.0)
  var nearby = reserving ? 1 : 0
  for i in range(64)
    if i==slot
      continue
    assume other = wc212_cover[i]
    if other.actor==net.helper && (reserving || actor==net.helper)
      continue
    if (other.epoch==wc_epoch && other.side==side && other.stopAt>now && other.endAt>now &&
        length_sq(other.sector.xz-best.sector.xz)<82.0*82.0)
      nearby++
  if nearby>=2
    prior.stopAt = -100.0
    return
  let eye = pos+float3(0.0,1.65,0.0)
  let watchEnd = eye+best.heading*min(140.0,length(best.sector.xz-pos.xz))
  if rayhit_smoke_occluders(eye,watchEnd)
    prior.stopAt = -100.0
    return
  let continuing = same && now<prior.stopAt && now<prior.endAt
  best.readyAt = now+0.22+0.025*float(actor % 6u)
  best.endAt = now+3.8
  if continuing
    best.endAt = prior.endAt
    if dot(prior.heading,best.heading)>0.88
      best.readyAt = prior.readyAt
      best.sampled = prior.sampled
      if dot(prior.heading,best.heading)>0.97
        best.heading = prior.heading
  prior = best

// One bounded pass at the existing radio cadence. No enemy positions are read here.
[never_inline]
def private wc212_dispatch(now : float)
  if (wc_epoch==0u || wc_epoch!=wc_intelEpoch || wc_frameAt<g_aimod_snap_frame ||
      wc_frameAt-g_aimod_snap_frame>0.15 || g_aimod_snap_count<1 || g_aimod_snap_count>=AIMOD_MAX_SNAP_UNITS)
    return
  for i in range(g_aimod_snap_count)
    assume a = g_aimod_snap[i]
    if a.effTeam<1 || a.effTeam>2 || !a.aiEnabled || !a.isGround || a.isPlayer
      continue
    let slot = aimod_snap_ground_bot_slot(a,a.effTeam)
    if slot<0 || slot>=64 || !wc212_free(slot,now)
      continue
    let stride = length(a.vel.xz)
    if stride<0.7 || stride>24.0 || dot(a.vel.xz,a.hullFwd.xz)<0.24*stride
      continue
    wc212_pick(slot,a.effTeam,uint(a.eid),a.pos,a.hullFwd,now)

def private wc212_current(slot,side : int; actor : uint; now : float) : bool
  if wc_epoch==0u || wc_epoch!=wc_intelEpoch || slot<0 || slot>=64 || actor==0u || side<1 || side>2
    return false
  assume cue = wc212_cover[slot]
  return (cue.epoch==wc_epoch && cue.actor==actor && cue.side==side && now>=cue.readyAt &&
    now<cue.stopAt && now<cue.endAt && wc212_free(slot,now))

[never_inline]
def private wc212_heading(slot,side : int; actor : uint; now : float; u : Unit const?) : float3
  if (!wc212_current(slot,side,actor,now) || u==null || u.isHumanPlayer || !u.isAlive || u.isDelayed || u.isLoading ||
      u.isReadyToDie || u.weap==null || uint(u.eid)!=actor)
    return float3(0.0)
  assume cue = wc212_cover[slot]
  let forward = u.unitTm[0]
  let axis = wc212_axis(slot,u.pos,forward)
  let limits = aimod_primary_limits(slot,u)
  if limits.y-limits.x<165.0
    return float3(0.0)
  let gap = cue.sector-u.pos
  if (axis==float3(0.0) || dot(gap,axis)<6.0 || dot(gap.xz,forward.xz)<0.16*length(gap.xz) ||
      dot(gap.xz,cue.heading.xz)<0.91*length(gap.xz) || dot(u.vel.xz,forward.xz)<0.3)
    return float3(0.0)
  return cue.heading

// Request a single normal local observation per admitted sector, never a shot or a target.
def private wc212_glance(slot,side : int; actor : uint; now : float; u : Unit const?) : bool
  if !wc212_current(slot,side,actor,now) || wc212_cover[slot].sampled
    return false
  if wc212_heading(slot,side,actor,now,u)==float3(0.0)
    return false
  wc212_cover[slot].sampled = true
  return true

[never_inline]
def private wc_reset_net()
  if wc_intelEpoch==wc_epoch
    return
  wc_intelEpoch = wc_epoch
  wc212_reset()
  wc_due = -1.0
  for i in range(3)
    let newNet = WcNet(epoch=wc_epoch)
    wc_net[i] = newNet
  for i in range(128)
    wc_intel[i] = WcSight()

[never_inline]
def private wc_sighting(slot : int; actor,victim : EntityId; side : int; now : float; own,other : Unit const?)
  if (wc_epoch==0u || wc_intelEpoch!=wc_epoch || side<1 || side>2 || slot<0 || slot>=64 ||
      own==null || other==null || own.isHumanPlayer || !own.isAlive || !other.isAlive || own.isDelayed ||
      other.isDelayed || other.isLoading || as_gm(other)==null || !actor || !victim || actor==victim)
    return
  if aimod_unit_effective_team(get_int(victim,"team") ?? 0,other)!=3-side
    return
  let base = slot*2
  var index = base
  if wc_intel[base].foe!=uint(victim) && (wc_intel[base+1].foe==uint(victim) || wc_intel[base+1].seen<wc_intel[base].seen)
    index++
  assume v = wc_intel[index]
  assume s = g_aimod_states[slot]
  let hit = s.lastDamageAttacker==victim && now>=s.lastDamageAt && now-s.lastDamageAt<=0.75
  if v.observer==uint(actor) && v.foe==uint(victim) && now>=v.seen && now-v.seen<(hit ? 0.15 : 0.38)
    return
  let eye = own.pos+float3(0.0,1.85,0.0)
  let point = other.unitTm*other.boundingBox.center
  if !aimod_is_finite_v3(point) || length_sq(point-eye)>1400.0*1400.0 || wc046_blocked(slot,actor,victim,eye,point,now)
    return
  if ground_ai_surface_depth(actor,victim,eye,point)<=0.0
    return
  let resisted = wf_bot[slot].hardTarget==victim && now<wf_bot[slot].hardUntil
  let shot = wf_bot[slot].lastVictim==victim ? wf_bot[slot].lastRound : -100.0
  wc_record(v,wc_epoch,uint(actor),uint(victim),side,now,own.pos,point,hit,resisted,shot)

def private wc_dead(actor,killer : EntityId; side : int; now : float)
  if wc_epoch==0u || wc_intelEpoch!=wc_epoch || !actor
    return
  for t in range(1,3)
    if wc212_scout[t].target==uint(actor) || wc212_scout[t].reporter==uint(actor)
      wc212_scout[t] = WcMark()
  for i in range(128)
    wc_loss(wc_intel[i],wc_epoch,uint(actor),uint(killer),side,now)

def private wc_player_side() : int
  let player = player_get_local()
  return player!=null ? int(player.team) : 0

def private wc_air_player(side : int) : uint
  let player = player_get_local()
  if player==null || int(player.team)!=side
    return 0u
  let u = getControlledUnit(*player)
  if u==null || !u.isAlive || u.isLoading || u.isDelayed || int(u.army)!=side || as_gm(u)!=null
    return 0u
  return uint(u.eid)

def private wc_read_position(text : string; var p : float3&) : bool
  if length(text)>100
    return false
  let fields <- split(text,"|")
  if length(fields)!=3
    return false
  let x <- try_to_float(fields[0])
  let y <- try_to_float(fields[1])
  let z <- try_to_float(fields[2])
  if !is_ok(x) || !is_ok(y) || !is_ok(z)
    return false
  p = float3(unwrap(x),unwrap(y),unwrap(z))
  return aimod_is_finite_v3(p) && abs(p.x)<1000000.0 && abs(p.z)<1000000.0 && abs(p.y)<100000.0

def private wc_nearby(side : int; pos : float3; now : float)
  for i in range(g_aimod_snap_count)
    assume a = g_aimod_snap[i]
    let j = aimod_snap_ground_bot_slot(a,side)
    if j<0 || g_aimod_states[j].role==AIMOD_ROLE_SPAA || aimod_xz_dist_sq(a.pos,pos)>420.0*420.0
      continue
    assume l = g_aimod_states[j].wcLife
    if !wc_ready(l,wc_epoch,now)
      continue
    l.mg.reportAt = now
    l.mg.sector = pos
    l.mg.assistUntil = now+5.0
  wc_next = min(wc_next,now+0.45)

[es(tag=server, on_appear)]
def wc_receive_es(evt : Event; openwt_event__kind : string; openwt_event__part : string; openwt_event__participants : int; openwt_event__victim : EntityId = INVALID_ENTITY_ID; openwt_event__offender : EntityId = INVALID_ENTITY_ID)
  if wc_epoch==0u || wc_intelEpoch!=wc_epoch
    return
  let playerMark = openwt_event__kind=="wc_player_hint"
  let asking = openwt_event__kind=="wc_air_request"
  if !playerMark && !asking && openwt_event__kind!="wc_contact_hint"
    return
  let side = openwt_event__participants
  if side<1 || side>2 || side!=wc_player_side()
    return
  let now = float(get_app().usefulTotalTime)
  assume net = wc_net[side]
  if asking
    let hero = wc_air_player(side)
    if hero!=0u && now>=net.nextAir
      net.airUnit = hero
      net.airUntil = now+5.0
      net.nextAir = now+12.0
      wc_stats.asks++
    return
  var pos = float3(0.0)
  if !wc_read_position(openwt_event__part,pos)
    return
  // An accepted native scout report carries a source, unlike a map click.
  if !playerMark && openwt_event__offender!=INVALID_ENTITY_ID
    if openwt_event__victim==INVALID_ENTITY_ID || openwt_event__offender==openwt_event__victim
      return
    var friendPresent = false
    var hostileGround = false
    for i in range(g_aimod_snap_count)
      assume sample = g_aimod_snap[i]
      if sample.eid==openwt_event__offender && sample.effTeam==side
        friendPresent = true
      if sample.eid==openwt_event__victim && sample.isGround && sample.effTeam==3-side
        hostileGround = true
    if friendPresent && hostileGround
      let verified = WcMark(kind=WC_PING_OTHER,pos=pos,at=now,reporter=uint(openwt_event__offender),target=uint(openwt_event__victim))
      wc212_scout[side] = verified
    return
  if playerMark
    if net.active.kind==WC_PING_PLAYER && now-net.active.at<3.0 && length_sq(net.active.pos.xz-pos.xz)<3600.0
      return
  else
    // An allied aircraft may have pinged another aircraft. Check only type/team,
    // never refresh a position or an aim target from a snapshot.
    if now<net.nextReport || wc_same_area(net.active,pos,uint(openwt_event__victim),now)
      return
    var ground = false
    for i in range(g_aimod_snap_count)
      assume observed = g_aimod_snap[i]
      if observed.eid==openwt_event__victim && observed.effTeam==3-side && observed.isGround
        ground = true
        break
    if !ground
      return
  wc_post(net,WcMark(kind=playerMark ? WC_PING_PLAYER : WC_PING_OTHER,pos=pos,at=now,target=playerMark ? 0u : uint(openwt_event__victim)))
  wc_nearby(side,pos,now)

[never_inline]
def private wc_publish(side : int; now : float)
  assume n = wc_net[side]
  let air = now<n.airUntil && n.airUnit!=0u && wc_air_player(side)==n.airUnit
  if (air ? now-n.active.at<2.5 : now<n.nextReport)
    return
  var best = -1.0
  var index = -1
  var reason = 0
  for i in range(128)
    assume s = wc_intel[i]
    if s.epoch!=wc_epoch || s.team!=side
      continue
    var kind = 0
    let score = wc_priority(n,s,side,now,air,kind)
    if score>best
      best = score
      index = i
      reason = kind
  if index<0
    return
  assume v = wc_intel[index]
  let point = v.at
  let observer = EntityId(v.observer)
  let target = EntityId(v.foe)
  v.marked = now
  wc_post(n,WcMark(kind=reason,pos=point,at=now,reporter=v.observer,target=v.foe))
  wc_nearby(side,point,now)
  if side!=wc_player_side()
    return
  let kind = air ? "wc_air_mark" : "wc_ground_mark"
  createEntity("openwt_combat_record") <| $(init)
    init |> set("openwt_event__kind",kind)
    init |> set("openwt_event__offender",observer)
    init |> set("openwt_event__victim",target)
    init |> set("openwt_event__participants",side)
    init |> set("openwt_event__ttl",1.5)
    init |> set("openwt_event__part","{point.x}|{point.y}|{point.z}")
  if air
    wc_stats.airMarks++
  elif reason==WC_PING_LOSS
    wc_stats.lossMarks++
  elif reason==WC_PING_HIT
    wc_stats.hitMarks++
  else
    wc_stats.fightMarks++

// One helper per team, never the sole nearby defender. No target ID is copied to a car.
def private wc_free_for_help(slot : int; now : float) : bool
  assume s = g_aimod_states[slot]
  assume l = s.wcLife
  return (wc_commanded(slot,now) && s.committedGoal==l.goal && s.role!=AIMOD_ROLE_SPAA && l.duel.action==0 && !s.currentTargetEid &&
    s.retreatUntil<=now && s.spawnCleared && now-s.lastDamageAt>6.0 && now-s.lastVisibleEnemyAt>4.0 &&
    now-s.lastShotFiredAt>4.0 && !g_udk_peeks[slot].active && !wf_recovering(slot,now) &&
    wf_bot[slot].orderUntil<=now && wf_bot[slot].duckUntil<=now)

// Recheck the home objective on every movement update. A guard that has
// died, moved out, been reassigned or started repairs no longer covers it.
def private wc_has_guard(side,goal,exceptSlot : int; now : float) : bool
  if goal<0 || goal>2 || (g_aimod_alert_team[goal]==side && g_aimod_alert_until[goal]>now)
    return false
  for i in range(g_aimod_snap_count)
    assume a = g_aimod_snap[i]
    let j = aimod_snap_ground_bot_slot(a,side)
    if j<0 || j==exceptSlot
      continue
    assume s = g_aimod_states[j]
    if (s.role==AIMOD_ROLE_SPAA || s.committedGoal!=goal || s.retreatUntil>now || !s.spawnCleared ||
        !wc_ready(s.wcLife,wc_epoch,now) || s.wcLife.supportUntil>now || wf_recovering(j,now) ||
        (s.wcLife.goal>=0 && s.wcLife.goal!=goal))
      continue
    if aimod_xz_dist_sq(a.pos,g_aimod_map_anchors.goalPos[goal])<130.0*130.0
      return true
  return false

[never_inline]
def private wc_relief(side : int; now : float; owners : int[3] const&)
  assume net = wc_net[side]
  if net.active.kind==0 || now-net.active.at>7.0 || now<net.nextPlan || net.helper!=0u
    return
  net.nextPlan = now+1.0
  var best = 1.0e8
  var pick = -1
  for i in range(g_aimod_snap_count)
    assume a = g_aimod_snap[i]
    let slot = aimod_snap_ground_bot_slot(a,side)
    if slot<0 || !wc_free_for_help(slot,now) || uint(a.eid)==net.active.reporter || length(a.vel.xz)>5.5
      continue
    let goal = g_aimod_states[slot].wcLife.goal
    if owners[goal]!=side || g_aimod_map_anchors.goalPos[goal]==float3(0.0)
      continue
    let dist = aimod_xz_length(a.pos-net.active.pos)
    let home = aimod_xz_length(a.pos-g_aimod_map_anchors.goalPos[goal])
    if dist<55.0 || dist>310.0 || home>165.0 || !wc_has_guard(side,goal,slot,now)
      continue
    let cost = dist+(g_aimod_states[slot].role==AIMOD_ROLE_LIGHT_FLANKER ? -45.0 : 0.0)
    if cost<best
      best = cost
      pick = i
  if pick<0
    return
  assume chosen = g_aimod_snap[pick]
  let selected = aimod_snap_ground_bot_slot(chosen,side)
  if selected<0
    return
  net.helper = uint(chosen.eid)
  assume l = g_aimod_states[selected].wcLife
  l.supportId = net.serial
  l.supportUntil = net.active.at+16.0
  l.hasApproach = false
  l.lockTo = max(l.lockTo,l.supportUntil)
  l.road.state = 2
  g_udk_ref_expire[selected] = 0.0
  aimod_clear_via(selected)
  wc_stats.assignments++

def private wc_dispatch_pings(now : float; owners : int[3] const&)
  if wc_epoch==0u || wc_epoch!=wc_intelEpoch || now<wc_due
    return
  wc_due = now+0.28
  for side in range(1,3)
    wc_publish(side,now)
    wc_relief(side,now,owners)
  wc212_dispatch(now)

[never_inline]
def private wc_flank(unit : Unit const?; var ctx : AiModNavCtx&; caps : AiModNavCaps const&) : bool
  assume l = g_aimod_states[ctx.slot].wcLife
  if wc_epoch==0u || ctx.now>=l.supportUntil || ctx.myEffTeam<1 || ctx.myEffTeam>2
    return false
  assume net = wc_net[ctx.myEffTeam]
  if (net.serial!=l.supportId || net.helper!=uint(ctx.eid) || !wc_free_for_help(ctx.slot,ctx.now) ||
      ctx.curGoal!=l.goal || !caps.valid[ctx.curGoal] || caps.owner[ctx.curGoal]!=ctx.myEffTeam || !v23_grid_is_ready() ||
      !wc_has_guard(ctx.myEffTeam,ctx.curGoal,ctx.slot,ctx.now))
    g_udk_ref_expire[ctx.slot] = 0.0
    l.supportUntil = -1.0
    l.hasApproach = false
    return false
  if !l.hasApproach
    let spot = net.active.pos
    let dir = aimod_xz_normalize(spot-ctx.myPos,ctx.myFwd)
    let lateral = float3(-dir.z,0.0,dir.x)
    let signSide = ((uint(net.serial)+uint(ctx.eid)) & 1u)==0u ? 1.0 : -1.0
    let span = clamp(length(spot.xz-ctx.myPos.xz)*0.32,34.0,68.0)
    for k in range(2)
      let raw = spot-dir*28.0+lateral*(k==0 ? span*signSide : -span*signSide)
      var p = raw
      if (!wf_project_nav(unit,ctx,raw,p) || !aimod_dest_within_combat_envelope(unit,ctx,caps,p) ||
          aimod_in_enemy_spawn_zone(p,unit.army,ctx.myEffTeam,ctx.enemySpawnPos,28.0) || !wc_width_ok(p,dir,ctx.halfWidth))
        continue
      let travel = wc_length(ctx.myPos,p)
      if travel<12.0 || travel>min(350.0,1.5*length(ctx.myPos.xz-p.xz)+8.0)
        continue
      l.approach = p
      l.hasApproach = true
      break
    if !l.hasApproach
      l.supportUntil = -1.0
      return false
  ctx.destination = l.approach
  ctx.stagingOverwatch = true
  return true
