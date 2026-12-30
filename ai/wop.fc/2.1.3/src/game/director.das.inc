// The server bridge supplies one bound entity. Do not reuse stale data or accept baseMode.
var private wc_epoch = 0u
var private wc_seed = 0u
var private wc_routeAfter = -1.0
var private wc_session = 0u
var private wc_serial = 0u
var private wc_started = 0.0
var private wc_next = -1.0
var private wc_frameAt = -1.0
var private wc_lastOwners = int3(-9)
var private wc_running = false
var private wc_sides = int3(0)
var private @safe_when_uninitialized wc_board : WcBoard

// GC102-046. Optical gating only. These records never supply an aim point.
// Bot slots are recycled. Owner, victim, mission generation and clock must match.
struct Wc046Trace
  foe : uint = 0u
  touched : float = -100.0
  lastDense : float = -100.0
  edgeSince : float = -100.0
  edgeAt : float = -100.0
  nextProbe : float = -100.0
  eye : float3
  bearing : float3
  span : float = -1.0

struct Wc046Bank
  epoch : uint = 0u
  owner : uint = 0u
  used : int = 0
  time : float = -100.0
  @safe_when_uninitialized rays : Wc046Trace[16]

var private @safe_when_uninitialized wc046_bank : Wc046Bank[64]

def private wc046_reset(slot : int)
  wc046_bank[slot].used = 0
  wc046_bank[slot].epoch = 0u

[never_inline]
def private wc046_index(var bank : Wc046Bank&; owner,foe : uint; now : float) : int
  if bank.epoch!=wc_epoch || bank.owner!=owner || bank.time>now
    bank.used = 0
    bank.owner = owner
    bank.epoch = wc_epoch
  bank.time = now
  var pick = 0
  var oldest = 1.0e9
  for i in range(bank.used)
    assume c = bank.rays[i]
    if c.foe==foe
      return i
    // Prefer to evict clear lines. Never reuse another victim's timer.
    let rank = max(c.touched, max(c.lastDense+0.80,c.edgeAt+0.10))
    if rank<oldest
      oldest = rank
      pick = i
  if bank.used<16
    pick = bank.used
    bank.used++
  bank.rays[pick] = Wc046Trace()
  bank.rays[pick].foe = foe
  return pick

// First evidence of a rising veil. A single grazing ray is insufficient.
// The scalar query provided by the engine is never replaced with a timer.
[never_inline]
def private wc046_ray(slot : int; owner,foe : uint; a,b : float3; now : float) : bool
  if !aimod_is_finite_v3(a) || !aimod_is_finite_v3(b)
    return true
  let dense = rayhit_smoke_occluders(a,b)
  if wc_epoch==0u || slot<0 || slot>=64 || owner==0u || foe==0u || owner==foe
    return dense
  let delta = b-a
  let span = length(delta)
  if !(span>0.25 && span<20000.0)
    return dense
  assume bank = wc046_bank[slot]
  let idx = wc046_index(bank,owner,foe,now)
  assume h = bank.rays[idx]
  let dir = delta/span
  // Do not transfer the tail to a different corridor after a flank or a teleport.
  if (h.span<0.0 || now-h.touched>1.1 || length_sq(a-h.eye)>196.0 ||
      abs(h.span-span)>20.0 || length_sq(dir-h.bearing)*span*span>196.0 ||
      dot(dir,h.bearing)<0.92)
    h = Wc046Trace()
    h.foe = foe
    h.eye = a
    h.bearing = dir
    h.span = span
  h.touched = now
  if dense
    h.lastDense = now
    h.eye = a
    h.bearing = dir
    h.span = span
    h.edgeAt = -100.0
    h.edgeSince = -100.0
    h.nextProbe = now+0.80
    return true
  if now-h.lastDense<0.80
    return true
  if span>=4.0 && now>=h.nextProbe
    h.nextProbe = now+0.060
    let side = float3(dir.z,0.0,-dir.x)*0.38
    let down = float3(0.0,0.40,0.0)
    let leftA = a-down+side
    let leftB = b-down+side
    let rightA = a-down-side
    let rightB = b-down-side
    if rayhit_smoke_occluders(leftA,leftB) && rayhit_smoke_occluders(rightA,rightB)
      if h.edgeSince<0.0
        h.edgeSince = now
      h.edgeAt = now
    elif now-h.edgeAt>0.20
      h.edgeSince = -100.0
  // A stable low bank that never obscures the main ray cannot keep a tank blind.
  return h.edgeSince>=0.0 && now-h.edgeAt<0.10 && now-h.edgeSince<0.35

def private wc046_blocked(slot : int; actor,foe : EntityId; a,b : float3; now : float) : bool
  return wc046_ray(slot,uint(actor),uint(foe),a,b,now)

[never_inline]
def private wc046_hidden(slot : int; actor,foe : EntityId; own,other : Unit const?; now : float) : bool
  if wc_epoch==0u || slot<0 || own==null || other==null || as_gm(other)==null
    return false
  let eye = own.pos+float3(0.0,1.85,0.0)
  let mid = other.unitTm*other.boundingBox.center
  return wc046_blocked(slot,actor,foe,eye,mid,now)

[never_inline]
def private wc_bind(now, frameTime : float)
  var selected = 0u
  var nonce = 0u
  var records = 0
  query() <| $ [es] (eid : EntityId; openwt_battle__id : string; openwt_battle__modeId : string; openwt_battle__group : string; openwt_battle__difficulty : string)
    records++
    if wc_mode(openwt_battle__modeId, openwt_battle__group, openwt_battle__difficulty)
      selected = uint(eid)
      nonce = ecs_hash(openwt_battle__id)
  if records != 1
    selected = 0u
  if wc_session != selected || (selected != 0u && nonce != wc_seed) || frameTime < wc_frameAt || now < wc_started
    wc_session = selected
    wc_seed = nonce
    wc_routeAfter = -1.0
    wc_stats = WcRunStats()
    wc_serial++
    wc_epoch = selected == 0u ? 0u : wc_serial
    wc_next = -1.0
    wc_started = now
    wc_lastOwners = int3(-9)
    wc_running = false
    wc_sides = int3(0)
  wc_frameAt = frameTime

def private wc_commanded(slot : int; now : float) : bool
  assume l = g_aimod_states[slot].wcLife
  return wc_running && wc_ready(l,wc_epoch,now) && l.expires > now && l.goal >= 0 && l.goal < 3

[never_inline]
def private wc_assign(team : int; now : float; owners : int3) : bool
  assume b = wc_board
  let wcLevel = g_ground_lane_map>=0 ? nav263_lane_name(g_ground_lane_map) : ""
  b.team = team
  b.count = 0
  b.owners = owners
  b.weight = int3(0)
  b.help = int3(0)
  for c in range(3)
    b.valid[c] = g_aimod_map_anchors.goalPos[c] == float3(0.0) ? 0 : 1
    b.lost[c] = g_aimod_alert_team[c] == team && g_aimod_alert_until[c] > now ? 1 : 0
  for i in range(g_aimod_snap_count)
    assume snap = g_aimod_snap[i]
    if !snap.isGround || snap.effTeam != team
      continue
    if snap.isPlayer
      for c in range(3)
        if b.valid[c] != 0 && aimod_xz_dist_sq(snap.pos,g_aimod_map_anchors.goalPos[c]) < 14400.0
          b.weight[c]++
      continue
    let slot = aimod_snap_ground_bot_slot(snap, team)
    if slot < 0
      continue
    assume st = g_aimod_states[slot]
    assume l = st.wcLife
    if st.role == AIMOD_ROLE_SPAA || !wc_ready(l,wc_epoch,now)
      continue
    if now < l.mg.assistUntil
      for c in range(3)
        if b.valid[c]!=0 && aimod_xz_dist_sq(l.mg.sector,g_aimod_map_anchors.goalPos[c]) < 14400.0
          b.help[c] = 1
    let close = now-st.lastVisibleEnemyAt < 4.0 && st.lastVisibleEnemyDist < 120.0
    let busy = (l.crest.phase != 0 || l.duel.action != 0 || close || st.retreatUntil > now || g_udk_peeks[slot].active || wf_bot[slot].orderUntil > now ||
      wf_bot[slot].duckUntil > now || wf_bot[slot].pivotUntil > now || g_udk_phys_samples[slot].rollUntil > now ||
      g_udk_escape_until[slot] > now || g_udk_breakout_until[slot] > now || g_udk_maneuver_plans[slot].valid ||
      st.fsm2.phase == AIMOD_FSM2_UNSTICK_PULLBACK || st.fsm2.phase == AIMOD_FSM2_TOPOLOGY_RESET)
    if busy
      wc_revoke(l)
      continue
    var d = float3(0.0)
    for c in range(3)
      if b.valid[c] != 0
        d[c] = aimod_xz_length(g_aimod_map_anchors.goalPos[c]-snap.pos)
    let role = st.role == AIMOD_ROLE_LIGHT_FLANKER ? 1 : st.role == AIMOD_ROLE_HEAVY_BRAWLER ? 2 : st.role == AIMOD_ROLE_TD_SNIPER ? 3 : 0
    let known = l.goal >= 0 && l.goal < 3 && b.valid[l.goal] != 0 && now < l.expires
    let keep = known && (now < l.lockTo || d[l.goal] <= 35.0) && wc_lastOwners[l.goal] == owners[l.goal]
    var travel = d
    if now-wc_started<90.0 && l.pace>0.0 && length_sq(l.openingPos.xz-snap.pos.xz)<140.0*140.0
      for c in range(3)
        if b.valid[c]!=0
          let guide = wc210_guide(wcLevel,l.openingPos,g_aimod_map_anchors.goalPos[c])
          if guide.distance>0.0
            travel[c] = max(d[c],guide.distance-length(l.openingPos.xz-snap.pos.xz))
    let newCandidate = WcCandidate(slot=slot, pace=l.pace, accel=l.accel, travel=travel, role=role, dist=d, goal=l.goal, duty=l.duty, frozen=keep)
    b.rows[b.count] = newCandidate
    b.count++
    if b.count == 64
      break
  if !wc_plan(b, now-wc_started)
    return false
  wc210_handover(b,now-wc_started)
  var reservations : int[27]
  for i in range(27)
    reservations[i] = 0
  for passNo in range(2)
    for i in range(b.count)
      assume candidate = b.rows[i]
      if candidate.goal < 0
        continue
      assume car = g_aimod_states[candidate.slot].wcLife
      let existing = car.road.goal == candidate.goal && car.duty == candidate.duty && car.expires > now
      if (passNo == 0) != existing
        continue
      if !existing
        let key = wc_mix(wc_seed ^ uint(team*149+candidate.slot*313+candidate.goal*31+car.revision*17))
        let newRoad = WcRoad(goal=candidate.goal,key=key)
        car.road = newRoad
        car.road.band = candidate.duty==WC_CAPTURE ? 0 : wc_lane(reservations,candidate.goal,candidate.duty,key)
        g_udk_ref_expire[candidate.slot] = 0.0
        if now-wc_started<90.0
          let guide = wc210_guide(wcLevel,car.openingPos,g_aimod_map_anchors.goalPos[candidate.goal])
          if guide.distance>0.0
            if candidate.duty==WC_CAPTURE
              car.road.hint = guide.quick
            elif abs(car.road.band)>=2
              car.road.hint = car.road.band<0 ? guide.minus : guide.plus
      reservations[9*candidate.goal+car.road.band+4]++
  for i in range(b.count)
    assume row = b.rows[i]
    assume l = g_aimod_states[row.slot].wcLife
    if row.goal >= 0
      wc_issue(l,row.goal,row.duty,now)
    else
      wc_revoke(l)
  return true

[never_inline]
def private wc_direct(now : float; owners : int[3] const&) : bool
  if wc_epoch == 0u
    return false
  let o = int3(owners[0],owners[1],owners[2])
  if now >= wc_next || o != wc_lastOwners
    let red = wc_assign(1,now,o)
    let blue = wc_assign(2,now,o)
    wc_sides = int3(0,red ? 1 : 0,blue ? 1 : 0)
    wc_running = red || blue
    wc_next = now + (wc_running ? 4.0 : 0.5)
    wc_lastOwners = o
  return wc_running
struct WcRunStats
  released,guides,crests,withdrawals,returns : int = 0
  asks,airMarks,hitMarks,lossMarks,fightMarks,assignments : int = 0
  marks,probes,replies,ducks,stances,mg,track,cues,roads,rejected : int = 0
  reportAt : float = -1.0
var private wc_stats = WcRunStats()

def private wc_note(now : float)
  if wc_epoch==0u || now<wc_stats.reportAt
    return
  wc_stats.reportAt = now+45.0
  assume w = wc_stats
  print("WOP_COMMAND|v=212|roads={w.roads}|guide={w.guides}|release={w.released}|crest={w.crests}|pull={w.withdrawals}|rise={w.returns}|reject={w.rejected}|bait={w.probes}|reply={w.replies}|duck={w.ducks}|angle={w.stances}|mgReq={w.mg}|lowReq={w.track}|beltCue={w.cues}|view={w.marks}|airAsk={w.asks}|airMark={w.airMarks}|hitMark={w.hitMarks}|deathMark={w.lossMarks}|stallMark={w.fightMarks}|assist={w.assignments}\n")

// A brief impulse heard without visual confirmation cannot start a counter-peek.
[never_inline]
def private wc_watch_shot(actor : EntityId; location : float3; now : float)
  if wc_epoch==0u
    return
  for i in range(AIMOD_MAX_BOTS)
    if !g_aimod_used[i]
      continue
    assume l = g_aimod_states[i].wcLife
    if l.epoch!=wc_epoch || l.duel.foe!=uint(actor) || now-l.duel.seen>0.32
      continue
    if length_sq(l.duel.fix-location)<=144.0 && !wc046_ray(i,g_aimod_eids[i],uint(actor),l.duel.eye,location,now) && aimod_has_high_los(l.duel.eye,location)
      wc_impulse(l.duel,uint(actor),location,now)

