[never_inline]
def public wc210_guide(level:string; origin,cap:float3) : WcGuide
  var g = WcGuide()
  if level=="" || origin==float3(0.0) || cap==float3(0.0)
    return g
  wc210_lookup(level,origin,cap,g)
  if g.distance<=0.0 || (g.second<16900.0 && sqrt(g.second)-sqrt(g.best)<4.0)
    return WcGuide()
  return g

def public wc210_eta(meters,speed,accel : float) : float
  let pace = clamp(speed,5.0,25.0)
  return meters/pace + min(meters/pace,0.5*pace/clamp(accel,1.0,3.0))

def public wc210_detour(duty:int; via,direct,straight:float) : bool
  if !(direct>=100.0 && straight>=170.0 && via>0.0)
    return false
  if duty==WC_CAPTURE
    return via+3.0<direct
  let extra = duty==WC_FLANK ? 185.0 : duty==WC_SUPPORT ? 115.0 : 90.0
  let allowance = duty==WC_FLANK ? 1.24 : duty==WC_SUPPORT ? 1.16 : 1.12
  return via<=min(direct+extra,min(direct*allowance+5.0,max(straight*1.62,direct*1.035)))

struct public WcRoad
  goal : int = -1
  band : int = 0
  hint,start : float3 = float3(0.0)
  auditAt,advancedAt : float = -1.0
  bestPath : float = 1.0e6
  key : uint = 0u
  state : int = 0
  failures : int = 0
  via : float3 = float3(0.0)
  finalPos : float3 = float3(0.0)
  expires : float = -1.0
  retryAt : float = -1.0
  progressAt : float = -1.0
  bestRange : float = 1.0e6

struct public WcDuel
  foe : uint = 0u
  seen : float = -100.0
  fix : float3 = float3(0.0)
  eye : float3 = float3(0.0)
  flash : float = -100.0
  series : float = -100.0
  action : int = 0
  deadline : float = -1.0
  started : float = -1.0
  retryAt : float = -1.0
  checkAt : float = -1.0
  home : float3 = float3(0.0)
  outPos : float3 = float3(0.0)
  counter : bool = false
  side : float = 0.0
  lastSide : float = 0.0
  poseUntil : float = -1.0
  posted : bool = false

struct public WcMG
  foe : uint = 0u
  nextBurst : float = -1.0
  deadline : float = -1.0
  nextRound : float = -1.0
  think : float = -1.0
  shotsLeft : int = 0
  requests : int = 0
  startAmmo : int = 0
  trigger,triggerGroup,groupIndex : int = -1
  track : bool = false
  side : float = 1.0
  signalled : bool = false
  lastCue : float = -100.0
  reportAt : float = -100.0
  sector : float3 = float3(0.0)
  assistUntil : float = -1.0

struct public WcKit
  ready : bool = false
  front : float = 0.0
  flank : float = 0.0
  pointed : bool = false
  turretTrigger : int = -1
  turretIndex : int = -1
  limits : float4 = float4(0.0)
  rate : float2 = float2(0.0)

struct public WcCrest
  phase : int = 0
  foe : uint = 0u
  start,deadline,checkAt,seen : float = -1.0
  high,home,fix : float3 = float3(0.0)
  height : float = 0.0

struct public WcLife
  crest : WcCrest = WcCrest()
  openingPos : float3 = float3(0.0)
  pace : float = 0.0
  accel : float = 1.8
  road : WcRoad = WcRoad()
  supportId : int = 0
  supportUntil : float = -1.0
  approach : float3 = float3(0.0)
  hasApproach : bool = false
  duel : WcDuel = WcDuel()
  mg : WcMG = WcMG()
  kit : WcKit = WcKit()
  epoch : uint = 0u
  reported : float = -100.0
  safety : int = 0
  untilAt : float = -1.0
  retryAt : float = -1.0
  refuge : float3 = float3(0.0)
  guardHit : float = -100.0
  guardSlip : bool = false
  guardSlipAfter,guardSlipEnd : float = -1.0
  guardSmokeAt,guardTurnAt,guardUntil : float = -1.0
  guardSide : float = 1.0
  guardPivot : bool = false
  guardAxis : float3 = float3(0.0)
  goal : int = -1
  duty : int = 0
  expires : float = -1.0
  lockTo : float = -1.0
  revision : int = 0

struct public WcCandidate
  pace : float = 0.0
  accel : float = 1.8
  travel : float3 = float3(0.0)
  slot : int = -1
  role : int = 0
  dist : float3 = float3(0.0)
  goal : int = -1
  duty : int = 0
  frozen : bool = false

struct public WcBoard
  @safe_when_uninitialized rows : WcCandidate[64]
  count : int = 0
  phase : int = 0
  weight : int3 = int3(0)
  owners : int3 = int3(-1)
  valid : int3 = int3(0)
  lost : int3 = int3(0)
  help : int3 = int3(0)
  team : int = 0

def public wc_mode(id, groupName, difficulty : string) : bool
  return id == "offline_army_realistic" && groupName == "army" && difficulty == "realistic"

def public wc_ready(life : WcLife const&; epoch : uint; now : float) : bool
  return epoch != 0u && life.epoch == epoch && life.safety == WC_OK && life.reported <= now && now-life.reported <= 3.0

def public wc_revoke(var life : WcLife&)
  life.road = WcRoad()
  life.supportUntil = -1.0
  life.hasApproach = false
  life.goal = -1
  life.duty = 0
  life.expires = -1.0
  life.lockTo = -1.0

def public wc_issue(var life : WcLife&; goal, duty : int; now : float)
  if life.goal != goal || now >= life.expires
    life.supportUntil = -1.0
    life.hasApproach = false
  if life.goal != goal || life.duty != duty || now >= life.expires
    life.revision++
    life.lockTo = now + 12.0
  life.goal = goal
  life.duty = duty
  life.expires = now + 6.0

// Role indices are local to the planner: 0 medium, 1 fast, 2 heavy, 3 TD.
[never_inline]
def public wc_plan(var board : WcBoard&; elapsed : float) : bool
  if board.count < 1 || board.count > 64 || (board.team != 1 && board.team != 2)
    return false
  var controlled = 0
  var total = 0
  for c in range(3)
    if board.valid[c] != 0
      total++
      if board.owners[c] == board.team
        controlled++
  if total == 0
    return false
  let late = elapsed >= 150.0 && board.count <= 3
  let defend = controlled*2 > total
  board.phase = late ? (defend ? 3 : 4) : (elapsed < 90.0 ? 1 : 2)
  var load = board.weight
  var front = int3(0)
  for i in range(board.count)
    assume row = board.rows[i]
    let validOrder = row.frozen && row.goal >= 0 && row.goal < 3 && board.valid[row.goal] != 0
    if validOrder && (!late || (defend && board.owners[row.goal] == board.team))
      load[row.goal]++
      if row.duty == WC_CAPTURE || row.duty == WC_GUARD
        front[row.goal]++
    else
      row.goal = -1
      row.duty = 0
  // A nearby teammate can take over the lead without changing corridors.
  for c in range(3)
    if board.valid[c] == 0 || front[c] > 0
      continue
    var nearest = -1
    var dist = 1.0e20
    for i in range(board.count)
      if board.rows[i].goal == c && board.rows[i].dist[c] < dist
        nearest = i
        dist = board.rows[i].dist[c]
    if nearest >= 0
      board.rows[nearest].duty = board.owners[c] == board.team ? WC_GUARD : WC_CAPTURE
      front[c]++
  // Fill uncovered objectives with the nearest appropriate free vehicle first.
  // When few remain, concentrate on one recoverable point or split the defence.
  var focus = -1
  var fastTaken = 0
  for passIndex in range(board.count)
    var pick = -1
    var dest = -1
    var best = 1.0e20
    for i in range(board.count)
      assume row = board.rows[i]
      if row.goal >= 0
        continue
      for c in range(3)
        if board.valid[c] == 0
          continue
        let own = board.owners[c] == board.team
        if late && ((defend && !own) || (!defend && own) || (!defend && focus >= 0 && c != focus))
          continue
        let first = front[c] == 0
        var score = row.dist[c] + float(load[c])*285.0
        if first
          score -= own ? (defend ? 1300.0 : 440.0) : 1900.0
          if !own && board.phase==1 && row.pace>0.0
            // Estimate arrival without touching gearing, throttle, spawn times or traction.
            let travel = row.travel[c]>0.0 ? row.travel[c] : row.dist[c]
            score += 12.0*wc210_eta(travel,row.pace,row.accel)-row.dist[c]
            if row.role==3
              score += 120.0
          else
            score += row.role == 1 ? (fastTaken == 0 ? -115.0 : 75.0) : row.role == 3 ? 220.0 : 0.0
        if !own && board.owners[c] == 0
          score -= 110.0
        if own && !defend
          score += 380.0
        if board.phase == 2 && board.lost[c] != 0 && !own && load[c] < 2
          score -= 490.0
        if board.help[c] != 0 && !late && load[c] < 2
          score -= 270.0
        if score < best
          best = score
          pick = i
          dest = c
    if pick < 0
      break
    assume chosen = board.rows[pick]
    chosen.goal = dest
    focus = dest
    if front[dest] == 0
      chosen.duty = board.owners[dest] == board.team ? WC_GUARD : WC_CAPTURE
      front[dest]++
      if chosen.role == 1
        fastTaken++
    elif chosen.role == 3
      chosen.duty = WC_SUPPORT
    elif (chosen.role == 1 || (board.phase==1 && chosen.pace>=15.0)) && !late
      chosen.duty = WC_FLANK
    else
      chosen.duty = WC_LINE
    load[dest]++
  return true

// No command can authorize fire. Health changes invalidate the previous lease.
def public wc_observe(var life : WcLife&; epoch : uint; now : float; disabled : bool)
  if life.epoch != epoch || now < life.reported
    life = WcLife(epoch=epoch)
  life.reported = now
  if disabled
    life.duel = WcDuel()
    life.mg = WcMG()
    wc_revoke(life)
    life.guardSlip = false
    life.crest = WcCrest()
    life.safety = WC_DISABLED
    life.untilAt = now + 2.0
  elif life.safety == WC_DISABLED
    life.safety = WC_RECOVER
    life.untilAt = now + 2.0

def public wc_survive(var life : WcLife&; now : float; gunDown, impaired, threatened, canRetreat, arrived : bool) : int
  if life.safety == WC_DISABLED
    return WC_DISABLED
  if life.safety == WC_WITHDRAW && (arrived || !canRetreat || now >= life.untilAt)
    life.safety = WC_SHELTER
    life.untilAt = now + 3.0
    life.retryAt = now + 4.5
  if life.safety == WC_WITHDRAW
    return WC_WITHDRAW
  if gunDown || (impaired && threatened)
    wc_revoke(life)
    if threatened && canRetreat && now >= life.retryAt
      life.safety = WC_WITHDRAW
      life.untilAt = now + 3.6
    else
      if life.safety != WC_SHELTER
        life.untilAt = now + 2.0
      life.safety = WC_SHELTER
  elif life.safety == WC_SHELTER && now >= life.untilAt
    life.safety = WC_RECOVER
    life.untilAt = now + 2.0
  elif life.safety == WC_RECOVER && now >= life.untilAt
    life.safety = WC_OK
  return life.safety

// Stable preferences per battle and order. No frame-to-frame random steering.
def public wc_mix(value : uint) : uint
  var x = value + 0x9e3779b9u
  x = (x ^ (x >> 16u))*0x21f0aaadu
  x = (x ^ (x >> 15u))*0x735a2d97u
  return x ^ (x >> 15u)

def public wc_factor(key : uint) : float
  return float(wc_mix(key) & 65535u)/65535.0

def public wc_lane(counts : int[27] const&; goal, duty : int; key : uint) : int
  if goal < 0 || goal > 2
    return 0
  var best = 1.0e9
  var result = 0
  for lane in range(-4,5)
    let width = abs(lane)
    if (duty == WC_CAPTURE && width > 1) || (duty == WC_FLANK && width < 2)
      continue
    let preferred = duty == WC_FLANK ? 4 : duty == WC_CAPTURE ? 0 : duty == WC_SUPPORT ? 2 : 1
    let index = goal*9+lane+4
    let adj = (lane > -4 ? counts[index-1] : 0) + (lane < 4 ? counts[index+1] : 0)
    let choice = 1.65*float(counts[index]) + 0.32*float(adj) + 0.23*float(abs(width-preferred)) + wc_factor(key+uint(lane+7)*71u)
    if choice < best
      result = lane
      best = choice
  return result

def public wc_waypoint(start, finish : float3; road : WcRoad const&) : float3
  let delta = finish-start
  let dist = length(delta.xz)
  if dist < 170.0 || road.band == 0
    return finish
  let attempt = uint(road.failures)
  let key = road.key+attempt*113u
  // A short approach near the departure side avoids repeating three blocked middle crossings.
  let along = attempt==3u ? 0.21+0.115*wc_factor(key+5u) : 0.32+0.28*wc_factor(key+5u)
  let lateral = float3(-delta.z,0.0,delta.x)/dist
  let spread = min(dist*0.235,168.0)*(0.84+0.20*wc_factor(key+8u))
  let wing = float(road.band)*0.25*(attempt==0u ? 1.0 : attempt==1u ? 0.72 : -0.78)
  let narrow = (road.band<0 ? -1.0 : 1.0)*min(86.0,min(0.20*dist,spread*(0.16+0.082*float(abs(road.band)))))
  return start + delta*along + lateral*(attempt==3u ? narrow : wing*spread)

def public wc_budget(duty : int) : float
  return duty==WC_CAPTURE ? 1.12 : duty==WC_FLANK ? 1.39 : 1.27

def public wc_path_ok(first, second, direct, straight : float; duty : int) : bool
  if !(first > 38.0 && second > 52.0 && direct >= 100.0 && straight >= 170.0)
    return false
  // A river crossing can make the native route longer than 1.78 x the straight line.
  // Permit at most 6% over that already long route. Preserve the duty budget in all cases.
  return first+second <= min(direct*wc_budget(duty)+8.0,max(straight*1.78,direct*1.06))

def public wc_road_active(var road : WcRoad&; now : float; pos, end : float3) : bool
  if road.state != 1
    return false
  let gap = length(pos.xz-road.via.xz)
  if (gap < 24.0 || now >= road.expires || length_sq(road.finalPos.xz-end.xz)>10000.0 ||
      dot(road.via.xz-pos.xz,end.xz-pos.xz) <= 0.0)
    road.state = 2
    return false
  if gap + 7.0 < road.bestRange
    road.bestRange = gap
    road.progressAt = now
  if now-road.progressAt > 10.0
    road.state = 2
    return false
  return true



// Close range: inputs are the vehicle's own state and a recent, visually confirmed contact.
// A shot impulse is only a possible opening. Never read the opponent's reload clock.
let public WC_TEST = 1
let public WC_BACK = 2
let public WC_WAIT = 3
let public WC_REPLY = 4
let public WC_DUCK = 5
let public WC_MARK = 1
let public WC_TRACK = 2

def public wc_contact(var d : WcDuel&; foe : uint; eye,fix : float3; now : float)
  if foe == 0u || now < d.seen
    return
  if foe != d.foe || now-d.seen > 5.0
    let keep = d.retryAt
    d = WcDuel(foe=foe,retryAt=keep)
  d.seen = now
  d.eye = eye
  d.fix = fix

def public wc_impulse(var d : WcDuel&; foe : uint; point : float3; now : float)
  if d.foe == 0u || d.foe != foe || now < d.seen || now-d.seen > 0.32 || length_sq(point-d.fix)>144.0
    return
  if now-d.flash < 0.85
    d.series = now
  d.flash = now

def public wc_abort(var d : WcDuel&; now : float)
  d.action = 0
  d.counter = false
  d.retryAt = max(d.retryAt,now+7.0)

def public wc_bait_chance(d : WcDuel const&; kit : WcKit const&; now,dist,speed : float; key : uint) : bool
  if (d.foe==0u || d.action!=0 || now<d.retryAt || now<d.checkAt || now-d.seen<0.12 || now-d.seen>3.1 ||
      dist<24.0 || dist>165.0 || speed>3.5 || now-d.series<2.0 || now-d.flash<1.7)
    return false
  let odds = kit.front>=70.0 && kit.flank>=30.0 ? 0.69 : kit.front>0.0 && kit.front<25.0 ? 0.18 : 0.40
  return wc_factor(key) < odds

def public wc_probe_start(var d : WcDuel&; pos,exitPos : float3; now : float; key : uint)
  d.home = pos
  d.outPos = exitPos
  d.started = now
  d.deadline = now+1.4+0.65*wc_factor(key+4u)
  d.action = WC_TEST
  d.counter = false
  d.retryAt = now+11.0+6.0*wc_factor(key+13u)

def public wc_step(var d : WcDuel&; now : float; position : float3; damaged,ownShot,reloading,visible : bool) : int
  let elapsed = now-d.started
  let atHome = length_sq(position.xz-d.home.xz)<3.24
  let fresh = d.flash>=d.started && now-d.flash>=0.0 && now-d.flash<2.7 && now-d.series>2.0
  if d.action == WC_TEST
    if ownShot || damaged || reloading || fresh || now>=d.deadline || (visible && elapsed>=0.45) || length_sq(position.xz-d.outPos.xz)<2.25
      d.action = WC_BACK
      d.deadline = now+3.2
      d.counter = !ownShot && !damaged && !reloading
  elif d.action == WC_REPLY
    if ownShot || damaged || reloading || now>=d.deadline || now-d.series<=1.0
      d.action = WC_BACK
      d.counter = false
      d.deadline = now+3.2
  elif d.action == WC_BACK || d.action == WC_DUCK
    if damaged || reloading || ownShot || now-d.series<=1.0
      d.counter = false
    if atHome
      d.action = WC_WAIT
      d.deadline = now+0.85
    elif now>=d.deadline
      wc_abort(d,now)
  elif d.action == WC_WAIT
    if d.counter && fresh && !reloading && !damaged && !ownShot && now-d.flash>=0.58 && now-d.seen<=3.0
      d.action = WC_REPLY
      d.deadline = now+2.55
      d.counter = false
    elif now>=d.deadline || damaged || now-d.series<1.0
      wc_abort(d,now)
  return d.action

// Return the small signed change from front-on, not an absolute hull angle.
def public wc_pose(var d : WcDuel&; kit : WcKit const&; side,offset : float; era : int; now : float) : float
  if kit.pointed || era>=2 || kit.front<28.0 || kit.flank<14.0 || kit.front>350.0 || kit.flank>200.0
    return 0.0
  if d.poseUntil<now || d.lastSide==0.0
    d.lastSide = abs(offset)>0.06 ? (offset>0.0 ? 1.0 : -1.0) : side
    d.poseUntil = now+3.5
  let rel = clamp(kit.flank/kit.front,0.0,1.0)
  let angle = min(0.44,atan(rel)*0.73)
  return d.lastSide*(angle < 0.115 ? 0.0 : angle)

def public wc_cancel_burst(var mg : WcMG&; now : float)
  if mg.shotsLeft > 0
    mg.nextBurst = max(mg.nextBurst,now+1.0)
  mg.shotsLeft = 0
  mg.deadline = -1.0

def public wc_burst(var mg : WcMG&; foe : uint; now,dist : float; ready,seen,loading : bool; key : uint) : int
  if !seen || !ready || foe==0u || dist<6.0 || dist>155.0
    wc_cancel_burst(mg,now)
    return 0
  if mg.foe != foe
    wc_cancel_burst(mg,now)
    mg.foe = foe
    mg.signalled = false
    mg.nextBurst = max(mg.nextBurst,now+0.16+0.26*wc_factor(key))
  if mg.shotsLeft>0 && now>=mg.deadline
    wc_cancel_burst(mg,now)
  if mg.shotsLeft==0 && now>=mg.nextBurst
    if mg.signalled && !loading && dist>65.0
      return 0
    let roll = wc_mix(key+uint(mg.requests*113))
    mg.track = dist<=95.0 && (loading || mg.signalled)
    mg.side = (roll & 1u)==0u ? -1.0 : 1.0
    mg.shotsLeft = (mg.track ? 5 : 3)+int((roll>>1u)%3u)
    mg.nextRound = now
    mg.deadline = now + (mg.track ? 0.98 : 0.63)
    mg.nextBurst = now+2.1+wc_factor(roll+42u)*2.3
  if mg.shotsLeft<=0 || now<mg.nextRound
    return 0
  return mg.track ? WC_TRACK : WC_MARK

def public wc_round(var mg : WcMG&; now : float)
  mg.shotsLeft = max(0,mg.shotsLeft-1)
  mg.requests++
  mg.nextRound = now+0.078
  mg.signalled = true

def public wc_ally_near_ray(pos,vel,origin,dir : float3; span,halfWidth,halfLength,age : float) : bool
  let margin = max(1.8,sqrt(halfWidth*halfWidth+halfLength*halfLength))+0.65 + min(3.0,length(vel)*age)
  let rel = pos-origin
  let along = clamp(dot(rel,dir),0.0,span+4.0)
  return length_sq(rel-dir*along) <= margin*margin



// Team reports contain frozen observations. No lookup of a victim's live position.
let public WC_PING_FIGHT = 1
let public WC_PING_HIT = 2
let public WC_PING_LOSS = 3
let public WC_PING_AIR = 4
let public WC_PING_PLAYER = 5
let public WC_PING_OTHER = 6

struct public WcSight
  epoch,observer,foe : uint = 0u
  team : int = 0
  seen,first,hit,loss,resisted,shot,marked : float = -100.0
  at,anchor,origin : float3 = float3(0.0)
  checks : int = 0
  rounds : int = 0
  gone : bool = false

struct public WcMark
  pos : float3 = float3(0.0)
  at : float = -100.0
  target : uint = 0u
  reporter : uint = 0u
  kind : int = 0

struct public WcNet
  epoch : uint = 0u
  active,previous,oldest : WcMark = WcMark()
  nextReport,nextAir,airUntil,recheck,nextPlan : float = -1.0
  helper : uint = 0u
  serial : int = 0
  airUnit : uint = 0u

def public wc_record(var v : WcSight&; epoch,observer,foe : uint; side : int; now : float;
                     selfPos,observed : float3; damaged,resisted : bool; lastShot : float)
  if epoch==0u || observer==0u || foe==0u || observer==foe || (side!=1 && side!=2)
    return
  if (epoch!=v.epoch || observer!=v.observer || foe!=v.foe || v.team!=side || v.gone ||
      now<v.seen || now-v.seen>5.0 || length_sq(v.anchor.xz-observed.xz)>24.0*24.0 ||
      length_sq(v.origin.xz-selfPos.xz)>32.0*32.0)
    v = WcSight(epoch=epoch,observer=observer,foe=foe,team=side,first=now,anchor=observed,origin=selfPos)
  v.at = observed
  if now-v.seen>=0.15
    v.checks++
  v.seen = now
  if damaged
    v.hit = now
  if resisted
    v.resisted = now
  if lastShot>v.shot && lastShot>=v.first && lastShot<=now
    v.shot = lastShot
    v.rounds++

def public wc_loss(var v : WcSight&; epoch,dead,killer : uint; side : int; now : float)
  if epoch==0u || v.epoch!=epoch
    return
  if v.foe==dead
    v.epoch = 0u
  elif v.observer==dead && !v.gone
    v.gone = true
    if v.team==side && v.foe==killer && killer!=0u && now>=v.seen && now-v.seen<=3.0
      v.loss = now

def public wc_same_area(p : WcMark const&; point : float3; foe : uint; now : float) : bool
  if p.kind==0 || now<p.at
    return false
  return (now-p.at<18.0 && length_sq(p.pos.xz-point.xz)<85.0*85.0) || (foe!=0u && p.target==foe && now-p.at<25.0)

def public wc_priority(n : WcNet const&; v : WcSight const&; side : int; now : float; air : bool; var reason : int&) : float
  reason = 0
  let age = now-v.seen
  if (n.epoch==0u || n.epoch!=v.epoch || v.team!=side || v.foe==0u || v.observer==0u || age<0.0 ||
      age>4.5 || now-v.marked<25.0 || wc_same_area(n.active,v.at,v.foe,now) ||
      wc_same_area(n.previous,v.at,v.foe,now) || wc_same_area(n.oldest,v.at,v.foe,now))
    return -1.0
  let stalled = v.seen-v.first>=7.0 && v.checks>=4 && length_sq(v.origin.xz-v.at.xz)<220.0*220.0
  let hard = now-v.resisted<=6.0 || v.rounds>=2
  let ambush = now-v.hit>=0.3 && now-v.hit<=3.8
  if air
    if v.gone || age>2.4 || !(hard || stalled || ambush || (v.seen-v.first>4.5 && v.checks>=3))
      return -1.0
    reason = WC_PING_AIR
    return (hard ? 90.0 : 0.0)+(stalled ? 68.0 : 0.0)+(ambush ? 30.0 : 0.0)+min(14.0,v.seen-v.first)-age*8.0
  if v.gone
    if now-v.loss<0.45 || now-v.loss>3.8
      return -1.0
    reason = WC_PING_LOSS
    return 120.0-age*4.0
  if ambush && age<=2.5
    reason = WC_PING_HIT
    return 97.0-age*4.0
  if (stalled || (hard && v.seen-v.first>2.5)) && age<=3.75
    reason = WC_PING_FIGHT
    return 60.0+min(20.0,v.seen-v.first)+(hard ? 11.0 : 0.0)-age*4.0
  return -1.0

def public wc_post(var net : WcNet&; item : WcMark)
  net.oldest = net.previous
  net.previous = net.active
  net.active = item
  net.serial++
  net.helper = 0u
  net.nextPlan = item.at
  net.nextReport = item.at + (item.kind==WC_PING_PLAYER ? 5.0 : 8.0)
  if item.kind==WC_PING_AIR
    net.airUnit = 0u
    net.airUntil = -1.0



// Endgame reserves. These are tactical movement orders only. A gun SPAA keeps its
// original class, radar, weapon control, native alert response and ability to stop.
struct public WcAaCar
  id : uint = 0u
  pos : float3 = float3(0.0)
  caliber : float = 0.0
  halfWidth : float = 1.7
  travel : float3 = float3(0.0)
  watching : bool = false
  rejected : int = -1

struct public WcAaTask
  id : uint = 0u
  goal : int = -1
  depart : float = -1.0

struct public WcAaSide
  @safe_when_uninitialized cars : WcAaCar[64]
  @safe_when_uninitialized orders : WcAaTask[2]
  count,other,cover : int = 0
  team : int = 0
  shortage : float = -1.0
  armed : bool = false

struct public WcAaMap
  @safe_when_uninitialized pos : float3[3]
  owner : int3 = int3(-1)
  radius : float3 = float3(0.0)

def public wc_aa_reset(var side : WcAaSide&; team : int)
  side.team = team
  side.count = 0
  side.other = 0
  side.cover = 0
  side.shortage = -1.0
  side.armed = false
  for j in range(2)
    side.orders[j] = WcAaTask()

def public wc_aa_gun(caliber : float) : bool
  return caliber>=0.0195 && caliber<=0.090

def public wc_aa_quota(var s : WcAaSide&; m : WcAaMap const&; elapsed,now : float) : int
  if (s.team!=1 && s.team!=2) || elapsed<0.0 || s.count<0 || s.count>64
    return 0
  var valid = 0
  var held = 0
  for i in range(3)
    if m.owner[i]<0 || m.owner[i]>2 || m.radius[i]<=1.0
      continue
    valid++
    if m.owner[i]==s.team
      held++
  // Empty ground at initial spawn, temporary air spawns and repair waves must
  // not trigger an opening rush. A sole ground teammate can still need help.
  let emergency = s.other==0 && elapsed>=115.0
  let thin = s.other==1 && elapsed>=180.0 && held==0
  if valid==0 || held*2>=valid || !(emergency || thin)
    s.shortage = -1.0
    s.armed = false
    return 0
  if s.shortage<0.0 || now<s.shortage
    s.shortage = now
  if now-s.shortage >= (emergency ? 9.0 : 16.0)
    s.armed = true
  if !s.armed || s.count==0
    return 0
  // Prefer one gun carrier when somebody else is pushing. Keep one AA in
  // reserve when available. A lone gun carrier is allowed to be the last push.
  let limit = emergency && valid-held>=2 && s.count+s.cover>=3 ? 2 : 1
  return min(min(limit,s.count),valid-held)

[never_inline]
def public wc_aa_plan(var s : WcAaSide&; m : WcAaMap const&; elapsed,now : float)
  let quota = wc_aa_quota(s,m,elapsed,now)
  var next = fixed_array(WcAaTask(),WcAaTask())
  var used = int3(0)
  for j in range(quota)
    var best = 1.0e9
    for k in range(s.count)
      assume car = s.cars[k]
      if car.id==0u || !wc_aa_gun(car.caliber) || (j>0 && car.id==next[0].id)
        continue
      for c in range(3)
        if (used[c]!=0 || car.rejected==c || m.owner[c]<0 || m.owner[c]>2 || m.owner[c]==s.team ||
            m.radius[c]<=1.0)
          continue
        let direct = length(car.pos.xz-m.pos[c].xz)
        let distance = car.travel[c]>0.0 ? car.travel[c] : direct
        if car.travel[c]<0.0
          continue
        if !(distance>=0.0 && distance<=6000.0)
          continue
        var keep = false
        var start = now+0.5+float(j)*1.8
        for t in range(2)
          if s.orders[t].id==car.id && s.orders[t].goal==c
            keep = true
            start = s.orders[t].depart
        let urgent = direct<m.radius[c]+4.0
        let cost = (distance+(car.watching ? 185.0 : 0.0)-min(car.caliber*1750.0,100.0)-
          (keep ? 490.0 : 0.0)-(urgent ? 700.0 : 0.0)+(m.owner[c]==0 ? 0.0 : 30.0))
        if cost<best || (cost==best && car.id<next[j].id)
          best = cost
          // Dagor forbids constructing into a slot while reading through an alias.
          next[j].id = car.id
          next[j].goal = c
          next[j].depart = start
    if next[j].id!=0u
      used[next[j].goal] = 1
  for j in range(2)
    s.orders[j] = next[j]

