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

// This hook lives in the stock Ground RB SPAA movement owner, not the PID.
// The runtime's generic ground driver intentionally excludes anti-air vehicles.
struct WcAaDrive
  id : uint = 0u
  goal : int = -1
  destination,last : float3 = float3(0.0)
  prepared,arrived : bool = false
  tried,progress,lastFrame : float = -1.0
  failures : int = 0
  attemptNo : int = 0

struct WcAaEstimate
  id : uint = 0u
  point : float3 = float3(0.0)
  travel : float3 = float3(-1.0)
  owners : int3 = int3(-1)
  update : float = -1.0

struct WcAaBlock
  id : uint = 0u
  goal : int = -1
  untilAt : float = -1.0

var private @safe_when_uninitialized wcAaSides : WcAaSide[3]
var private @safe_when_uninitialized wcAaCars : WcAaDrive[4]
var private @safe_when_uninitialized wcAaRoute : GroundDriveRoute[4]
var private @safe_when_uninitialized wcAaBlocked : WcAaBlock[16]
var private @safe_when_uninitialized wcAaEst : WcAaEstimate[128]
var private @safe_when_uninitialized wcAaMap : WcAaMap
var private wcAaSession = 0u
var private wcAaToken = 0u
var private wcAaStamp = -1.0
var private wcAaBorn = -1.0
var private wcAaNext = -1.0
var private wcAaFresh = -1.0

def private wc_aa_session(id,token : uint; now : float)
  if wcAaSession!=id || wcAaToken!=token || now<wcAaStamp
    wcAaSession = id
    wcAaToken = token
    wcAaNext = -1.0
    wcAaBorn = now
    wcAaFresh = -1.0
    for i in range(3)
      wc_aa_reset(wcAaSides[i],i)
    for i in range(128)
      wcAaEst[i].id = 0u
    for j in range(4)
      wcAaCars[j] = WcAaDrive()
    for i in range(16)
      wcAaBlocked[i] = WcAaBlock()
  wcAaStamp = now

def private wc_aa_skip(id : uint; now : float) : int
  for i in range(16)
    if wcAaBlocked[i].id==id && wcAaBlocked[i].untilAt>now
      return wcAaBlocked[i].goal
  return -1

def private wc_aa_cooldown(var d : WcAaDrive&; now : float)
  var index = 0
  for i in range(16)
    if wcAaBlocked[i].id==d.id || wcAaBlocked[i].untilAt<=now
      index = i
      break
    if wcAaBlocked[i].untilAt<wcAaBlocked[index].untilAt
      index = i
  let blockedTask = WcAaBlock(id=d.id,goal=d.goal,untilAt=now+18.0)
  wcAaBlocked[index] = blockedTask
  print("WOP_COMMAND|aa=reroute|goal={d.goal}\n")
  d.prepared = false
  d.failures = 0
  wcAaNext = now

// Ignore MG-only vehicles and unavailable guns on missile/gun hybrids.
// The equipped weapon and current belt decide, never the vehicle's name.
[never_inline]
def private wc_aa_weapons(unit : Unit const?; var cover : bool&) : float
  if unit==null || unit.weap==null
    return 0.0
  var sizeM = 0.0
  for group in fixed_array(WeaponTriggerGroups.TRIGGER_GROUP_PRIMARY,WeaponTriggerGroups.TRIGGER_GROUP_SECONDARY,WeaponTriggerGroups.TRIGGER_GROUP_MACHINE_GUN)
    get_weapons_by_trigger_group(unit.weap.Weapons,group) <| $(weapons : array<Weapon const? const> const#)
      for weapon in weapons
        if weapon==null || weapon.isDummyGun || weapon.countBullets<=0
          continue
        if weapon.prop.launcher
          cover = true
          continue
        let gun = as_gun(weapon)
        if (gun==null || gun.isInoperable || gun.properties==null ||
            int(gun.loadedBulletType)<0 || int(gun.loadedBulletType)>=length(gun.properties.bulletSets))
          continue
        assume belt = gun.currentBulletSet
        let size = length(belt.bullet)
        if belt.bulletsCount<=0 || size<=0
          continue
        let bullet = belt.bullet[int(uint(belt.bulletsBorn)%uint(size))]
        if bullet==null
          continue
        let physics = get_proj_ballistics(*bullet)
        if physics==null || !(physics.caliber>0.0)
          continue
        cover = true
        // Missile containers include 70/72/80 mm rounds. On this build the
        // overlapping SAM packs hold 4-16 per mount, checked default cannon belts at least 90.
        // Use design capacity here; a gun with its last few rounds still counts.
        if weapon.fullBullets>=24 && wc_aa_gun(physics.caliber)
          sizeM = max(sizeM,physics.caliber)
  return sizeM

def private wc_aa_caliber(unit : Unit const?) : float
  var cover = false
  return wc_aa_weapons(unit,cover)

[never_inline]
def private wc_aa_add(side : int; id : uint; pos : float3; now,caliber : float;
                      ground,player,bot,ordinary,antiAir,ready,mobile,alert,watching : bool; halfWidth : float = 1.7)
  if id==0u || side<1 || side>2 || !ground || !mobile
    return
  assume s = wcAaSides[side]
  if player
    s.other++
    return
  if !bot || !ordinary
    return
  if !antiAir
    s.other++
    return
  if !ready || alert
    return
  if !wc_aa_gun(caliber)
    if caliber>=0.0
      s.cover++
    return
  if s.count>=64
    return
  let aaCandidate = WcAaCar(id=id,pos=pos,halfWidth=halfWidth,caliber=caliber,watching=watching,rejected=wc_aa_skip(id,now))
  s.cars[s.count] = aaCandidate
  s.count++

// Separate engine reads so the same scheduler and movement functions can be
// exercised with small, deterministic replacements for the ECS queries.
[never_inline]
def private wc_aa_bind(now : float)
  if wcAaStamp==now
    return
  var rows = 0
  var id = 0u
  var token = 0u
  query() <| $ [es] (eid : EntityId; openwt_battle__id,openwt_battle__modeId,openwt_battle__difficulty,openwt_battle__group : string)
    rows++
    if !openwt_battle__id.empty() && wc_mode(openwt_battle__modeId,openwt_battle__group,openwt_battle__difficulty)
      id = uint(eid)
      token = ecs_hash(openwt_battle__id)
  wc_aa_session(rows==1 ? id : 0u,token,now)

def private wc_aa_mesh() : bool
  // The native warm-up intentionally skips its mesh when the normal tank
  // override is installed. Bind this movement owner's mesh explicitly.
  var count = 0
  var ready = false
  query() <| $ [es] (ground_nav__level : string)
    count++
    ready = v23_grid_select_map(ground_nav__level)
  return count==1 && ready

def private wc_aa_caps() : bool
  var maps = 0
  wcAaMap.owner = int3(-1)
  wcAaMap.radius = float3(0.0)
  query() <| $ [es] (openwt_map__capture0,openwt_map__capture1,openwt_map__capture2 : string;
                      openwt_map__owner0,openwt_map__owner1,openwt_map__owner2 : int;
                      openwt_map__radius0,openwt_map__radius1,openwt_map__radius2 : float)
    maps++
    let names = fixed_array<string>(openwt_map__capture0,openwt_map__capture1,openwt_map__capture2)
    let owners = int3(openwt_map__owner0,openwt_map__owner1,openwt_map__owner2)
    let radii = float3(openwt_map__radius0,openwt_map__radius1,openwt_map__radius2)
    for i in range(3)
      if names[i].empty() || radii[i]<=1.0
        continue
      let center = get_area_center_by_name(names[i])
      if center==float3(0.0)
        continue
      wcAaMap.pos[i] = center
      wcAaMap.owner[i] = owners[i]
      wcAaMap.radius[i] = radii[i]
  return maps==1

def private wc_aa_footprint(goal : int; pos : float3) : bool
  var inside = false
  query() <| $ [es] (openwt_map__capture0,openwt_map__capture1,openwt_map__capture2 : string)
    let name = goal==0 ? openwt_map__capture0 : goal==1 ? openwt_map__capture1 : openwt_map__capture2
    if !name.empty()
      let footprint = float3(pos.x,wcAaMap.pos[goal].y,pos.z)
      inside = is_in_mission_area(footprint,name)
  return inside

def private wc_aa_mobile(unit : Unit const?; var turnRadius : float&) : bool
  var ok = false
  query(unit.eid) <| $ [es] (vehicle_net_phys : VehiclePhysActor;
      openwt_ai__leftTrackBroken : bool = false; openwt_ai__rightTrackBroken : bool = false)
    assume damage = vehicle_net_phys.phys.currentState.damageState
    ok = (!openwt_ai__leftTrackBroken && !openwt_ai__rightTrackBroken && !damage.trackLBroken && !damage.trackRBroken &&
      damage.allowMoveControl && damage.driverReadyness>0.0 && damage.engineReadyness>0.0)
    if ok
      turnRadius = mission_drive_steering_radius(vehicle_net_phys)
  return ok

[never_inline]
def private wc_aa_roster(now : float)
  query() <| $ [es] (unit__ref : UnitRef; unit__missionName : string; vehicle_net_phys : VehiclePhysActor;
                      openwt_ai__enabled : bool = false; task_speed__ordinary : bool = false;
                      openwt_ai__antiAir : bool = false; openwt_ai__servicing : bool = false;
                      openwt_ai__leftTrackBroken : bool = false; openwt_ai__rightTrackBroken : bool = false;
                      spaa_departure__done : bool = false;
                      openwt_ai__alertTime : float = 0.0; openwt_ai__airTarget : EntityId = INVALID_ENTITY_ID)
    let u = unit__ref.unit
    if (u==null || !u.isAlive || u.isLoading || u.isDelayed || u.isReadyToDie || as_gm(u)==null ||
        int(u.army)<1 || int(u.army)>2 || openwt_ai__servicing || openwt_ai__leftTrackBroken || openwt_ai__rightTrackBroken)
      return
    assume dmg = vehicle_net_phys.phys.currentState.damageState
    if dmg.trackLBroken || dmg.trackRBroken || !dmg.allowMoveControl || dmg.driverReadyness<=0.0 || dmg.engineReadyness<=0.0
      return
    let human = u.isHumanPlayer || openwt_player_actor(unit__missionName)
    var cover = false
    let gunM = !human && openwt_ai__enabled && openwt_ai__antiAir && spaa_departure__done ? wc_aa_weapons(u,cover) : 0.0
    let cal = cover ? gunM : -1.0
    wc_aa_add(int(u.army),uint(u.eid),u.pos,now,cal,true,human,openwt_ai__enabled,task_speed__ordinary,openwt_ai__antiAir,
      spaa_departure__done,true,openwt_ai__alertTime>0.0,!!openwt_ai__airTarget,ground_ai_hull(u).y)

// Measure a reachable cap point on the selected mesh. A close target on the
// opposite side of a river can be the slowest real approach.
[never_inline]
def private wc_aa_estimate(pos : float3; index : int; halfWidth : float) : float
  let center = wcAaMap.pos[index]
  var end = center
  if !wc_cap_site(center,wcAaMap.radius[index],halfWidth,end) || !wc_aa_footprint(index,end)
    return -1.0
  let direct = length(end.xz-pos.xz)
  if direct<10.0
    return max(1.0,direct)
  return wc_length(pos,end)

[never_inline]
def private wc_aa_measure(var s : WcAaSide&; now : float)
  // At most two new vehicle estimates per side and second. Stale or unmeasured
  // approaches are never substituted for known routes in a fresh decision.
  var budget = 2
  for k in range(s.count)
    assume car = s.cars[k]
    assume memo = wcAaEst[(s.team-1)*64+k]
    car.travel = float3(-1.0)
    if (memo.id!=car.id || memo.owners!=wcAaMap.owner || now>=memo.update ||
        length_sq(memo.point.xz-car.pos.xz)>125.0*125.0)
      if budget<=0
        continue
      budget--
      let newEstimate = WcAaEstimate(id=car.id,point=car.pos,owners=wcAaMap.owner,update=now+18.0+float(car.id%4u))
      memo = newEstimate
      for i in range(3)
        if wcAaMap.owner[i]>=0 && wcAaMap.owner[i]!=s.team
          memo.travel[i] = wc_aa_estimate(car.pos,i,car.halfWidth)
    car.travel = memo.travel

[es(tag=server, no_order)]
def wc_aa_field_es(act : UpdateStageInfoAct)
  let now = act.curTime
  wc_aa_bind(now)
  if wcAaSession==0u || now-wcAaBorn<115.0 || now<wcAaNext
    return
  wcAaNext = now+1.0
  wcAaFresh = -1.0
  if !wc_aa_caps() || !wc_aa_mesh()
    for t in range(1,3)
      wc_aa_reset(wcAaSides[t],t)
    return
  for t in range(1,3)
    wcAaSides[t].count = 0
    wcAaSides[t].other = 0
    wcAaSides[t].cover = 0
  wc_aa_roster(now)
  for t in range(1,3)
    if wc_aa_quota(wcAaSides[t],wcAaMap,now-wcAaBorn,now)>0
      wc_aa_measure(wcAaSides[t],now)
    wc_aa_plan(wcAaSides[t],wcAaMap,now-wcAaBorn,now)
  wcAaFresh = now

// Park on the actual mission footprint. The map may have an obstructed centre.
[never_inline]
def private wc_aa_target(unit : Unit const?; hull,facing : float3; var d : WcAaDrive&) : bool
  let c = d.goal
  let center = wcAaMap.pos[c]
  let radius = wcAaMap.radius[c]
  let angle = float((d.attemptNo*5+int(d.id%11u))%12)*0.5235988
  let reach = d.attemptNo>=2 ? 0.0 : max(0.0,min(radius-hull.x-1.0,radius*0.38))
  var p = center+float3(cos(angle),0.0,sin(angle))*reach
  if !wc_cap_site(center,radius,hull.y,p) || !wc_aa_footprint(c,p)
    return false
  var landed = p
  if (!ground_ai_site(unit,p,facing,hull,landed) || !wc_aa_footprint(c,landed) ||
      !ground_ai_route_in_bounds(unit,landed) || length_sq(landed.xz-p.xz)>16.0)
    return false
  let direct = length(landed.xz-unit.pos.xz)
  let travel = wc_length(unit.pos,landed)
  if travel<0.0
    return false
  if travel>max(65.0,direct*1.55)
    let reference = wc_aa_estimate(unit.pos,c,hull.y)
    if reference<=0.0 || travel>reference*1.08+8.0
      return false
  d.destination = landed
  return true

[never_inline]
def private wc_aa_step(unit : Unit?; hull,facing : float3; var d : WcAaDrive&; var route : GroundDriveRoute&;
                       turnRadius,cruise,now : float) : bool
  let pos = unit.pos
  let speed = length(ground_ai_flat(unit.vel))
  let remaining = ground_ai_distance(pos,d.destination)
  let horizon = clamp(12.0+2.0*speed,12.0,36.0)
  var p = pos
  var clear = false
  var obstacle = GroundAiCrushable()
  if remaining>16.0
    clear = ground_nav_pick(route,unit,d.destination,facing,hull,turnRadius,horizon,speed,cruise,now,pos,false,0.0,p,obstacle)
  if !clear && remaining<=30.0
    clear = ground_ai_route_candidate(unit,d.destination,hull,turnRadius,horizon,pos,false,0.0,p,obstacle,-1.0,true)
  if !clear && remaining>12.0
    // Deployment can end facing away. A tank-route candidate cannot start
    // straight behind the hull. Use a checked forward turn, never a teleport.
    let wanted = normalize(ground_ai_flat(d.destination-pos))
    let alignment = dot(wanted,facing)
    if alignment<0.25
      let steer = facing.x*wanted.z-facing.z*wanted.x
      let side = abs(steer)<0.05 ? ((d.id & 1u)==0u ? 1.0 : -1.0) : (steer>0.0 ? 1.0 : -1.0)
      let reach = clamp(2.0*turnRadius+2.0,10.0,32.0)
      for turn in fixed_array(1.08,0.72,-1.08,-0.72)
        let theta = side*turn
        let dir = float3(facing.x*cos(theta)-facing.z*sin(theta),0.0,facing.x*sin(theta)+facing.z*cos(theta))
        if dot(dir,wanted)<alignment+0.10
          continue
        let step = pos+dir*reach
        if !ground_ai_route_in_bounds(unit,step)
          continue
        if ground_ai_route_candidate(unit,step,hull,turnRadius,reach,pos,false,0.0,p,obstacle,-1.0,true)
          clear = true
          break
  if !clear
    return false
  if remaining>45.0 && now>=route.laneCheckAt
    route.laneCheckAt = now+2.5+float(d.id%5u)*0.17
    var lane = p
    var laneCrush = GroundAiCrushable()
    if ground_ai_open_lane(unit,p,hull,turnRadius,0.0,int(d.id%32u),lane,laneCrush)
      p = lane
  let span = ground_ai_distance(pos,p)
  if !(span>0.7 && span<=45.0) || !ground_ai_route_in_bounds(unit,p)
    return false
  let dir = normalize(ground_ai_flat(p-pos))
  var limit = cruise
  if ground_ai_traffic(unit,dir,min(1.7,0.90+speed*0.06),max(2.0,speed),false,true,limit)
    return false
  let bend = ground_nav_corner_limit(route,pos,hull.x,speed,cruise)
  let request = min(ground_ai_speed(dir,facing,span,remaining,turnRadius,cruise),min(limit,bend))
  if !(request>0.0 && request<=12.0)
    return false
  var destination = unit.unitTm
  destination[3] = p
  destination[0] = dir
  destination[1] = float3(0.0,1.0,0.0)
  destination[2] = float3(-dir.z,0.0,dir.x)
  set_destination_way_point(unit,"USE_SPLINE",destination,request)
  return true

// True means this tick successfully replaced the ordinary idle HALT. Never
// override deployment, repair, burning, fleeing or native combat stop decisions.
[never_inline]
def private wc_aa_drive(unit : Unit?; name : string; ordinary : bool; gearing,now : float) : bool
  wc_aa_bind(now)
  if (wcAaSession==0u || wcAaFresh<0.0 || now<wcAaFresh || now-wcAaFresh>1.5 || !ordinary ||
      unit==null || unit.isHumanPlayer || openwt_player_actor(name) || !unit.isAlive || unit.isReadyToDie ||
      unit.isDelayed || unit.isLoading || as_gm(unit)==null || !v23_grid_is_ready())
    return false
  let team = int(unit.army)
  if team<1 || team>2
    return false
  let id = uint(unit.eid)
  var j = -1
  for k in range(2)
    if wcAaSides[team].orders[k].id==id && id!=0u
      j = k
  if j<0
    return false
  assume order = wcAaSides[team].orders[j]
  let goal = order.goal
  if (goal<0 || goal>2 || wcAaMap.owner[goal]==team || wcAaMap.owner[goal]<0 || now<order.depart ||
      wc_aa_skip(id,now)==goal || !wc_aa_gun(wc_aa_caliber(unit)))
    return false
  var radius = 0.0
  if !wc_aa_mobile(unit,radius)
    return false
  let index = (team-1)*2+j
  assume d = wcAaCars[index]
  assume route = wcAaRoute[index]
  if d.id!=id || d.goal!=goal || now-d.lastFrame>3.0 || now<d.lastFrame
    let newDrive = WcAaDrive(id=id,goal=goal,last=unit.pos,progress=now)
    d = newDrive
    print("WOP_COMMAND|aa=depart|side={team}|goal={goal}\n")
  d.lastFrame = now
  if wc_aa_footprint(goal,unit.pos)
    if !d.arrived
      print("WOP_COMMAND|aa=inside|side={team}|goal={goal}\n")
    d.arrived = true
    d.progress = now
    d.last = unit.pos
    return false
  d.arrived = false
  if length_sq(unit.pos.xz-d.last.xz)>=25.0
    d.last = unit.pos
    d.progress = now
    d.failures = 0
  if now-d.progress>15.0
    wc_aa_cooldown(d,now)
    return false
  if now<d.tried
    return false
  let hull = ground_ai_hull(unit)
  if length_sq(unit.unitTm[0].xz)<0.01
    return false
  let facing = normalize(ground_ai_flat(unit.unitTm[0]))
  let cruise = min(12.0,mission_drive_cruise(unit,gearing,0.76))
  if !(cruise>0.0)
    return false
  if !d.prepared
    d.prepared = wc_aa_target(unit,hull,facing,d)
    if d.prepared
      ground_nav_reset(route,unit.eid,d.destination,now)
      route.stalledUntil = 0.0
      route.laneCheckAt = now
    else
      d.attemptNo++
      d.failures++
      d.tried = now+1.3
      if d.failures>=3
        wc_aa_cooldown(d,now)
      return false
  if wc_aa_step(unit,hull,facing,d,route,radius,cruise,now)
    return true
  d.tried = now+0.48
  d.failures++
  if d.failures==4
    d.prepared = false
    d.attemptNo++
  if d.failures>=9
    wc_aa_cooldown(d,now)
  return false

