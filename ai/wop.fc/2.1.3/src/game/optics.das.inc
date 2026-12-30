
// Read the actual primary mount (trigger + ordinal), not an arbitrary MG.
[never_inline]
def private wop_read_mount(model : DataBlock const&; trigger, ordinal : int; var cfg : WopMount&) : bool
  let weapons = datablock_get_block_by_name(model,"commonWeapons")
  if weapons==null
    return false
  var index = 0
  var found = false
  var info = WopMount()
  datablock_for_each_block(*weapons,"Weapon") <| $(entry)
    if get_trigger_no_by_name(datablock_getStr(entry,"trigger",""))==trigger
      if index==ordinal
        found = true
        let stab = datablock_get_block_by_name(entry,"gunStabilizer")
        if stab!=null
          if datablock_getBool(*stab,"hasHorizontal",false)
            info.hLimit = datablock_getReal(*stab,"horizontalSpeedLimitKPH",0.0)
          if datablock_getBool(*stab,"hasVertical",false)
            info.vLimit = datablock_getReal(*stab,"verticalSpeedLimitKPH",0.0)
          let errors = datablock_get_block_by_name(*stab,"errorKPHToDegrees")
          if errors!=null
            for i in range(errors.paramCount)
              if info.count<5 && datablock_get_param_name(*errors,uint(i))=="row"
                info.curve[info.count] = datablock_getPoint2(*errors,i)
                info.count++
      index++
  if found
    cfg = info
  return found

[never_inline]
def private wop_load_mount(unit : Unit const?; turretNo : int; var cfg : WopMount&)
  if unit==null || unit.weap==null || cfg.turretNo==turretNo
    return
  var group = -1
  var ordinal = -1
  for i, turret in iter_range(unit.weap.turret), unit.weap.turret
    if i==turretNo
      group = int(turret.triggerNo)
      ordinal = int(turret.weaponIndex)
      break
  cfg = WopMount()
  let cls = get_string(unit.eid,"unit__className","")
  var found = group>=0 && unit.modBlk!=null && wop_read_mount(*unit.modBlk,group,ordinal,cfg)
  if !found && group>=0 && starts_with(to_lower(cls),"tankmodels/") && find(cls,"..")<0
    using() <| $(var model : DataBlock)
      if datablock_load(model,"gamedata/units/{cls}.blk", DataBlockReadFlag.ROBUST)
        found = wop_read_mount(model,group,ordinal,cfg)
  cfg.turretNo = turretNo
  print("WOP_MOUNT unit={cls} turret={turretNo} trigger={group} index={ordinal} found={found} horizontal={cfg.hLimit} vertical={cfg.vLimit} rows={cfg.count}\n")

[never_inline]
def private wop_curve(cfg : WopMount const&; kph : float) : float
  var last = float2(0.0)
  for i in range(cfg.count)
    let p = cfg.curve[i]
    if kph<=p.x
      return last.y + (p.y-last.y)*clamp((kph-last.x)/max(0.01,p.x-last.x),0.0,1.0)
    last = p
  return last.y


// Cues are deliberately imprecise, and never set the enemy, turret or driving destination.
[never_inline]
def private wop_suggest(slot : int; actor : EntityId; origin, clue : float3; now : float; priority, flags : int)
  assume view = g_aimod_states[slot].watch
  if view.confirmed || (view.cueUntil > now && view.cuePriority >= priority)
    return
  let delta = clue - origin
  let horiz = aimod_xz_length(delta)
  if horiz < 1.0
    return
  let key = uint(actor) * 0x9e3779b9u ^ uint(max(0,int(now*3.0)))
  let errorDeg = float(get_int(actor,"wop_fc__bearing") ?? 14)
  let bias = aimod_aim_signed_sample(key)*errorDeg*0.01745329
  view.cueYaw = atan2(delta.z,delta.x) + bias
  view.cuePitch = clamp(atan2(delta.y,horiz)+bias*0.16,-0.36,0.36)
  let search = (flags & 2048) != 0 ? float(get_int(actor,"wop_fc__locate") ?? 550)*0.001 : 0.0
  view.cueAt = now + (priority >= 3 ? search * clamp(horiz/900.0,0.25,1.25) : 0.12)
  view.cueUntil = view.cueAt + (priority >= 3 ? 1.85 : 1.15)
  view.cuePriority = priority

[never_inline]
def private wop_observe(slot : int; actor : EntityId; myTeam, flags, tier : int; now, aware, speed, hearing, radio : float;
                        eye, hull, gun : float3)
  assume state = g_aimod_states[slot]
  assume view = g_aimod_states[slot].watch
  let elapsed = now-view.tick
  let hullYaw = atan2(hull.z,hull.x)
  if elapsed < 0.0 || elapsed > 1.5
    view = WopEyes()
    view.yaw = hullYaw
    view.glanceSide = (uint(actor) % 2u) == 0u ? 1.0 : -1.0
    view.scanAt = now + 0.60 + 2.0*abs(aimod_aim_signed_sample(uint(actor)))
  view.tick = now
  let dt = clamp(elapsed,0.015,0.35)
  let baseWidth = float(get_int(actor,"wop_fc__fov") ?? 100)
  let scope = float(get_int(actor,"wop_fc__scope") ?? 16)
  let canZoom = (flags & 512) != 0
  let rate = float(get_int(actor,"wop_fc__sweep") ?? 100)*0.01
  let road = state.lastDestination-eye
  let route = aimod_xz_normalize(road,hull)
  let usable = state.lastDestination != float3(0.0) && aimod_xz_length(road)>6.0 && dot(route,hull)>-0.15
  let nearTurn = usable && dot(route,hull)<0.76
  var look = usable ? aimod_xz_normalize(hull*0.68+route*0.32,hull) : hull
  if speed<1.4 && !view.focus
    look = aimod_xz_normalize(gun*0.70+hull*0.30,hull)
  if (flags & 4096) != 0 && !view.focus
    // Use observed event positions only. Never follow the source vehicle after it moves.
    if state.lastDamageAt > view.lastImpact && now-state.lastDamageAt < 1.4
      view.lastImpact = state.lastDamageAt
      wop_suggest(slot,actor,eye,state.lastDamageAttackerPos,now,4,flags)
    assume sounds = g_aimod_acoustics
    for k in range(AIMOD_ACOUSTIC_SLOTS)
      let firedAt = sounds.expiresAt[k]-AIMOD_PERCEPTION_SHOT_ACOUSTIC_TTL_SEC
      if sounds.team[k]<=0 || sounds.team[k]==myTeam || firedAt<=view.lastAcoustic || now-firedAt>3.5 || now<firedAt
        continue
      let d = aimod_xz_length(sounds.pos[k]-eye)
      if d>hearing || now-firedAt < d/343.0
        continue
      view.lastAcoustic = firedAt
      wop_suggest(slot,actor,eye,sounds.pos[k],now,3,flags)
    if view.cueUntil<=now
      for j in range(AIMOD_MAX_BOTS)
        if j==slot || !g_aimod_used[j]
          continue
        assume allyView = g_aimod_states[j].watch
        if allyView.reportTeam!=myTeam || !allyView.reportTarget || allyView.reportAt<=view.lastRadio || now-allyView.reportAt>3.2
          continue
        let ai = aimod_find_unit_snapshot(EntityId(g_aimod_eids[j]))
        if ai<0 || g_aimod_snap[ai].effTeam!=myTeam || aimod_xz_dist_sq(eye,g_aimod_snap[ai].pos)>radio*radio
          continue
        view.lastRadio = allyView.reportAt
        wop_suggest(slot,actor,eye,allyView.reportPoint,now,2,flags)
        break

  var yawGoal = atan2(look.z,look.x)
  var pitchGoal = 0.0
  view.optic = 0
  view.width = baseWidth
  if !!view.focus && now-view.seenAt<=0.8
    // Follow only the previous optical sample. A lost contact cannot steer this view.
    let last = view.seenPoint-eye
    let d = aimod_xz_length(last)
    yawGoal = atan2(last.z,last.x)
    pitchGoal = atan2(last.y,max(d,0.5))
    if canZoom && d>480.0 && mod_wop_fc_in_view(view.yaw,view.pitch,yawGoal,pitchGoal,scope)
      view.optic = view.confirmed ? 3 : 2
      view.width = view.confirmed ? max(8.0,scope*0.70) : scope
  elif view.cueUntil>now && view.cueAt<=now
    yawGoal = view.cueYaw
    pitchGoal = view.cuePitch
    view.optic = 1
  elif view.reportAt<=now && now-view.reportAt<1.65 && !!view.reportTarget
    let frozen = view.reportPoint-eye
    yawGoal = atan2(frozen.z,frozen.x)
    pitchGoal = atan2(frozen.y,max(0.5,aimod_xz_length(frozen)))
  elif (flags & 4096)!=0 && wc212_current(slot,myTeam,uint(actor),now)
    let wcSector = wc212_cover[slot].heading
    yawGoal = atan2(wcSector.z,wcSector.x)
  elif (flags & 256) != 0
    if now>=view.scanAt
      view.cycle++
      let seed = uint(actor)*0x85ebca6bu ^ view.cycle*0x9e3779b9u
      let cycleTime = (speed>7.0 ? 5.0 : 4.1) * (1.0+aimod_aim_signed_sample(seed)*0.18) / clamp(aware*(0.90+float(tier)*0.10),0.60,1.45)
      view.scanAt = now+cycleTime
      view.glanceUntil = now+cycleTime*mod_wop_fc_side_fraction(speed,rate,nearTurn)
      view.glanceSide = -view.glanceSide
      let swing = (view.cycle % 5u == 0u && speed<7.0 ? 2.15 : 1.15) + aimod_aim_signed_sample(seed ^ 0xc2b2ae35u)*0.32
      view.glanceYaw = nearTurn ? atan2(route.z,route.x) : hullYaw+view.glanceSide*swing
    if now<view.glanceUntil
      yawGoal = view.glanceYaw
      view.optic = 1
    elif canZoom && speed<3.5 && view.scanAt-now<0.85
      view.width = scope
      view.optic = 2
  view.yaw = mod_wop_fc_turn(view.yaw,yawGoal,dt*(2.75+float(tier)*0.35))
  view.pitch = mod_wop_fc_turn(view.pitch,pitchGoal,dt*1.55)

[never_inline]
def private wop_optical_ray(eye, point : float3; trees : bool) : bool
  let ray = point-eye
  let d = length(ray)
  if d<1.0
    return true
  let direction = ray/d
  let start = eye+direction*0.45
  if rayhit_smoke_occluders(eye,point) || aimod_ray_blocked_by_hard_cover(start,direction,d-0.8)
    return false
  return !trees || !mod_wop_fc_blocked(eye,point)

// Only a single visible candidate can accumulate recognition time per observer.
[never_inline]
def private wop_candidate(slot : int; actor, other : EntityId; now, distance, otherSpeed, shotAge, crew, limit : float;
                          eye, position : float3; flags : int; var best : WopCandidate&)
  assume view = g_aimod_states[slot].watch
  let selected = view.focus==other
  let sensitivity = mod_wop_fc_sensitivity(actor,flags)
  let delta = position+float3(0.0,1.4,0.0)-eye
  let bearing = atan2(delta.z,delta.x)
  let elevation = atan2(delta.y,max(0.1,aimod_xz_length(delta)))
  let running = otherSpeed>1.5
  let flash = shotAge>=0.0 && shotAge<=1.1
  let effective = clamp(crew,0.45,1.0)
  let inVision = mod_wop_fc_in_view(view.yaw,view.pitch,bearing,elevation,view.width)
  if !inVision
    if wc_epoch!=0u && !view.focus && view.cueUntil<=now && distance<=max(limit,175.0) && (running || flash)
      let wc046Cue = position+float3(0.0,1.40,0.0)
      if wc046_blocked(slot,actor,other,eye,wc046Cue,now)
        return
    if !view.focus && view.cueUntil<=now && (flags & 4096)!=0 && running && distance<175.0*effective
      wop_suggest(slot,actor,eye,position,now,1,flags)
    elif !view.focus && view.optic<2 && (flash || (running && distance<430.0*effective)) && distance<limit && view.cueUntil<=now
      let hint = position+float3(0.0,1.4,0.0)
      if mod_wop_fc_in_view(view.yaw,view.pitch,bearing,elevation,view.width+48.0) && wop_optical_ray(eye,hint,(flags & 4)!=0) && mod_wop_fc_leaf(eye,hint,sensitivity)<1.0
        wop_suggest(slot,actor,eye,position,now,1,flags)
    return
  let aligned = cos(bearing-view.yaw)
  let reach = (view.optic>=2 || aligned>0.947 ? 1880.0 : 850.0)*effective
  let farLimit = min(limit,reach*(flash ? 1.55 : running ? 1.23 : 1.0))
  if distance>limit || (!selected && distance>farLimit)
    return
  if wc_epoch!=0u
    let wc046Candidate = position+float3(0.0,1.40,0.0)
    if wc046_blocked(slot,actor,other,eye,wc046Candidate,now)
      return
  let victim = get_unit_by_eid(other)
  if victim==null || !victim.isAlive || victim.isDelayed || as_gm(victim)==null
    return
  let mid = victim.unitTm * victim.boundingBox.center
  let height = clamp(victim.boundingBox.width.y,1.0,4.0)
  let top = mid+float3(0.0,height*0.30,0.0)
  let trees = (flags & 4)!=0
  let centerRay = wop_optical_ray(eye,mid,trees)
  let midLeaf = centerRay ? mod_wop_fc_leaf(eye,mid,sensitivity) : 0.0
  let centerClear = centerRay && midLeaf<1.0
  var leaf = midLeaf
  var aim = mid
  if !centerClear
    let upperRay = wop_optical_ray(eye,top,trees) && ground_ai_surface_depth(actor,other,eye,top)>0.0
    let upperLeaf = upperRay ? mod_wop_fc_leaf(eye,top,sensitivity) : 0.0
    if !upperRay || upperLeaf>=1.0
      if (midLeaf>=1.0 || upperLeaf>=1.0) && (view.leafMask & 1)==0
        view.leafMask = view.leafMask | 1
        print("WOP_LEAF blocked actor={uint(actor)} target={uint(other)} dist={distance} sensitivity={sensitivity} mid={midLeaf} upper={upperLeaf} upperRay={upperRay} locked={selected && view.confirmed}\n")
      return
    leaf = max(upperLeaf,midLeaf*0.45)
    aim = top
  if leaf>0.0 && (view.leafMask & 2)==0
    view.leafMask = view.leafMask | 2
    print("WOP_LEAF sparse actor={uint(actor)} target={uint(other)} dist={distance} sensitivity={sensitivity} density={leaf}\n")
  let partial = !centerClear || (distance>=300.0 && !wop_optical_ray(eye,mid-float3(0.0,height*0.16,0.0),trees))
  let sampleKey = uint(other)*0x85ebca6bu ^ uint(actor)*0x9e3779b9u ^ uint(max(0,int(now*0.42)))
  let missed = aimod_aim_signed_sample(sampleKey) > (running ? 0.94 : partial ? 0.42 : 0.73)
  if !selected && !flash && distance>520.0 && missed
    return
  let rank = (selected ? (view.confirmed ? 5000.0 : 1650.0) : 0.0) + 1200.0/(1.0+distance*0.003) + (flash ? 420.0 : 0.0) + aligned*170.0 + (distance<90.0 ? 1950.0 : 0.0)
  if rank>best.score
    best.eid = other
    best.point = aim
    best.distance = distance
    best.speed = otherSpeed
    best.upperOnly = partial
    best.foliage = leaf
    best.fired = flash
    best.score = rank

[never_inline]
def private wop_identified(slot : int; actor : EntityId; now, aware : float; flags, strength : int; best : WopCandidate const&) : bool
  assume view = g_aimod_states[slot].watch
  if !best.eid
    view.focus = INVALID_ENTITY_ID
    view.confirmed = false
    return false
  if view.focus!=best.eid || now<view.seenAt || now-view.seenAt>0.80
    view.focus = best.eid
    view.confirmed = false
    view.focusAt = now
    view.firedAt = -100.0
  view.seenPoint = best.point
  view.seenAt = now
  view.upperOnly = best.upperOnly
  if view.confirmed
    return true
  if best.fired && view.firedAt<view.focusAt
    view.firedAt = now
  let fired = view.firedAt>=view.focusAt
  let locateMs = get_int(actor,"wop_fc__locate") ?? 550
  let seed = uint(actor)*0x9e3779b9u ^ uint(best.eid)*0x85ebca6bu ^ uint(max(0,int(view.focusAt*10.0)))
  let needed = mod_wop_fc_recognize(best.distance,best.speed,aware,float(get_int(actor,"wop_fc__identify") ?? 100)*0.01,
    strength,flags,get_int(actor,"wop_fc__ridgeAt") ?? 650,get_int(actor,"wop_fc__ridge") ?? 800,locateMs,
    best.upperOnly,fired,aimod_aim_signed_sample(seed)) * (1.0+best.foliage*0.75)
  let afterShot = fired && (flags & 2048)!=0 ? float(locateMs)*0.001*clamp(best.distance/900.0,0.25,1.25) : 0.0
  if now-view.focusAt<needed || (fired && now-view.firedAt<afterShot)
    return false
  view.confirmed = true
  view.cueUntil = -1.0
  if view.logged<3
    view.logged++
    let elapsedTime = now-view.focusAt
    print("WOP_VIEW actor={uint(actor)} target={uint(best.eid)} mode={view.optic} dist={best.distance} partial={best.upperOnly} flash={fired} needed={needed} observed={elapsedTime} foliage={best.foliage}\n")
  return true
