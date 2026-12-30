options indenting = 2
module mod_wop_fc_policy_common shared
// wop.fc 1.3 for OpenWT 1.0.2 (9501ac2dfa2269b3)

require ecs
require math
require Unit
require Mission
require DagorDataBlock
require Dacoll
require CollisionTraces
require RendInst
require app
require DagorSystem

// OpenWT exposes the mounted device and enabled modifications on the actual bot.
[never_inline]
def public mod_wop_fc_laser(unit : Unit const?) : bool
  if unit == null
    return false
  let model = unit.modBlk
  if model != null
    let device = datablock_get_block_by_name(*model,"rangefinder")
    if datablock_getBool(*model,"hasLaserRangeFinder",false) || (device != null && datablock_getBool(*device,"isLaser",false))
      return true
  if unit.unitMod == null
    return false
  let catalog = datablock_get_block_by_name(get_modifications_blk(),"modifications")
  for index in range(0,getModCount(*unit.unitMod))
    let name = getModName(*unit.unitMod,index)
    if !hasMod(*unit.unitMod,name)
      continue
    if name == "modern_tank_laser_rangefinder" || name == "laser_rangefinder_lws" || name == "laser_rangefinder_lws_sep" || name == "laser_rangefinder_ircm_lws_t_90a"
      return true
    let upgrade = catalog != null ? datablock_get_block_by_name(*catalog,name) : null
    let effects = upgrade != null ? datablock_get_block_by_name(*upgrade,"effects") : null
    if effects != null && datablock_getBool(*effects,"isLaser",false) && (name == "modern_tank_stereo_rangefinder" || datablock_getBool(*effects,"rangefinderMounted",false))
      return true
  return false

[never_inline]
def public mod_wop_fc_blocked(fromPos, toPos : float3) : bool
  let delta = toPos - fromPos
  let dist = length(delta)
  if dist <= 1.0
    return false
  let dir = delta / dist
  let rayStart = fromPos + dir * 0.5
  return rayhit_normalized(rayStart, dir, dist - 0.75, ETF_RI | ETF_RI_TREES, -1)

def public mod_wop_fc_ready(var tracked : EntityId&; var since : float&; target : EntityId; now, delay : float) : bool
  if tracked != target || now < since
    tracked = target
    since = now
  return target != INVALID_ENTITY_ID && now - since >= delay

def public mod_wop_fc_can_target(isAir, isAA : bool) : bool
  return !isAir || isAA

def public mod_wop_fc_aim_sample(var key : uint) : float
  key = ((key >> 16u) ^ key) * 0x45d9f3bu
  key = ((key >> 16u) ^ key) * 0x45d9f3bu
  return float(((key >> 16u) ^ key) & 65535u) / 32767.5 - 1.0

[never_inline]
def public mod_wop_fc_aim_offset(distance, muzzleVelocity, rangePenalty : float; partialVegetation : bool;
                            shooter, target, shot : uint; hullRight : float3) : float3
  let key = shooter * 0x9e3779b9u ^ target * 0x85ebca6bu ^ shot * 0xc2b2ae35u
  let errorSample = mod_wop_fc_aim_sample(key)
  // Small-angle elevation error from an under/overestimate of range. Keep the same estimate until the shot.
  let speed = max(200.0, muzzleVelocity * 0.80)
  let flight = distance / speed
  let rangeErrorY = clamp(4.905 * flight * flight * 0.24 * rangePenalty * errorSample, -9.0, 9.0)
  let obscuredError = partialVegetation ? min(2.5, 0.0020 * distance) : 0.0
  let lateral = mod_wop_fc_aim_sample(key ^ 0x27d4eb2du) * obscuredError
  return float3(0.0, rangeErrorY + 0.50 * obscuredError * errorSample, 0.0) + hullRight * lateral


// Each timing control is expressed in milliseconds at 100% reaction.
def public mod_wop_fc_factor(metres : float; startM : int; laser : bool) : float
  return laser ? 0.0 : clamp((metres - float(startM)) / 1050.0, 0.0, 1.0)

def public mod_wop_fc_delay(flags, firstMs, farMs, laserMs, coverMs : int;
                           metres, factor, reaction : float; laser, partial : bool) : float
  let base = (flags & 8) != 0 ? float(firstMs) : 0.0
  let far = clamp((metres - 900.0) / 1100.0, 0.0, 1.0)
  let plain = (flags & 16) != 0 ? float(farMs) * (0.65 * factor + 0.25 * far) / 0.90 : 0.0
  let ranged = (flags & 32) != 0 ? float(laserMs) * far : 0.0
  let cover = partial && (flags & 64) != 0 ? float(coverMs) : 0.0
  return (max(base, laser ? ranged : plain) + cover) * 0.001 * clamp(reaction, 0.30, 3.0)

// Virtual observer. Only direction, not a firing solution, is returned by a cue.
def public mod_wop_fc_turn(current, wish, maximum : float) : float
  let d = atan2(sin(wish-current),cos(wish-current))
  let nextAngle = current + clamp(d,-maximum,maximum)
  return atan2(sin(nextAngle),cos(nextAngle))

def public mod_wop_fc_in_view(yaw, pitch, bearing, elevation, width : float) : bool
  let halfAngle = width * 0.00872664626
  return cos(bearing-yaw) >= cos(halfAngle) && abs(elevation-pitch) <= halfAngle * 0.62

def public mod_wop_fc_recognize(distance, speed, aware, factor : float; tier, flags, ridgeStart, ridgeMs, locateMs : int;
                                exposedTop, fired : bool; sample : float) : float
  let scale = (tier == 0 ? 1.24 : tier == 1 ? 1.0 : tier == 2 ? 0.85 : 0.74)
  let rangeK = clamp((distance-100.0)/1400.0,0.0,1.6)
  let baseTime = 0.31 + 1.35 * rangeK + 2.35 * rangeK * rangeK
  let moving = speed > 1.5
  let ridge = (flags & 1024) != 0 && exposedTop && !fired && distance >= float(ridgeStart)
  let silhouette = ridge ? float(ridgeMs) * 0.001 * clamp(distance/1000.0,0.75,1.6) : 0.0
  let locate = fired && (flags & 2048) != 0 ? float(locateMs) * 0.001 * clamp(distance/900.0,0.25,1.25) : 0.0
  let difficulty = scale * clamp(1.0 / sqrt(aware),0.80,1.55) * clamp(factor,0.3,2.5)
  let detail = baseTime * (moving ? 0.77 : 1.0) * (fired ? 0.62 : 1.0) * (1.0+0.19*sample)
  return clamp((detail + silhouette) * difficulty + locate,0.14,16.0)

def public mod_wop_fc_cap_fix(reporterTeam, observerTeam : int; age, separationSq, radiusSq, distanceSq : float) : bool
  return observerTeam > 0 && reporterTeam == observerTeam && age >= 0.0 && age <= 4.0 && separationSq <= 1000.0*1000.0 && distanceSq <= radiusSq

def public mod_wop_fc_side_fraction(speed, rate : float; nearTurn : bool) : float
  let fraction = nearTurn ? 0.48 : speed > 7.0 ? 0.22 : speed > 1.4 ? 0.36 : 0.27
  return clamp(fraction*rate,0.0,0.65)


def public mod_wop_fc_options(eid : EntityId) : int
  return get_int(eid, "wop_fc__flags") ?? 65535

def public mod_wop_fc_wait(eid : EntityId; flags : int; metres, factor, reaction : float; laser, partial : bool) : float
  return mod_wop_fc_delay(flags, get_int(eid, "wop_fc__first") ?? 350, get_int(eid, "wop_fc__far") ?? 900,
    get_int(eid, "wop_fc__laser") ?? 250, get_int(eid, "wop_fc__cover") ?? 350, metres, factor, reaction, laser, partial)

def public mod_wop_fc_spread(eid : EntityId; flags : int; factor : float) : float
  return (flags & 2) == 0 ? 0.0 : factor * float(get_int(eid, "wop_fc__error") ?? 100) * 0.01




// The RI transparency trace accumulates canopy opacity along the whole segment.
// Scale the stopping threshold, so multiple branches can occlude one line of sight.
def public mod_wop_fc_leaf_limit(sensitivity : int) : float
  return 30.0 / float(clamp(sensitivity,50,200))

[never_inline]
def public mod_wop_fc_leaf(eye, point : float3; sensitivity : int) : float
  if sensitivity<=0
    return 0.0
  let ray = point-eye
  let dist = length(ray)
  if dist<=1.0
    return 0.0
  let direction = ray/dist
  var t = dist-0.75
  var desc = RendInstDesc()
  var matId = -1
  var opacity = 0.0
  let threshold = mod_wop_fc_leaf_limit(sensitivity)
  let origin = eye+direction*0.5
  let opaque = traceTransparencyRayRIGenNormalized(origin,direction,t,threshold,desc,matId,opacity,-1,true)
  return opaque ? 1.0 : clamp(opacity/threshold,0.0,1.0)

def public mod_wop_fc_sensitivity(actor : EntityId; flags : int) : int
  return (flags & 8192)==0 ? 0 : (get_int(actor,"wop_fc__canopy") ?? 100)

// A shot keeps its draw while the gun traverses. No frame-by-frame lottery.
def public mod_wop_fc_no_miss(amount : int) : float
  let a = float(clamp(amount,25,200))*0.01
  return 1.0/(1.0+5.0*a*a)

def public mod_wop_fc_uniform(k : uint) : float
  return mod_wop_fc_aim_sample(k)*0.5+0.5

def public mod_wop_fc_deviate(k : uint) : float
  let sum = mod_wop_fc_aim_sample(k)+mod_wop_fc_aim_sample(k ^ 0x9e3779b9u)+mod_wop_fc_aim_sample(k ^ 0xc2b2ae35u)
  return clamp(sum*0.60,-1.5,1.5)

def public mod_wop_fc_coast(oldSpeed, speed, elapsed : float) : float
  let moving = clamp((speed-0.85)/9.0,0.0,1.35)
  return elapsed<0.0 ? moving : max(moving,oldSpeed-elapsed/0.85)

// Scale only the extra human estimation error. Never displace the game's physical gun.
[never_inline]
def public mod_wop_fc_rolling(metres, motion, crossSpeed : float; risk : float2; amount : int; key : uint) : float2
  if amount<=0 || metres<=250.0 || motion<=0.0 || mod_wop_fc_uniform(key)<mod_wop_fc_no_miss(amount)
    return float2(0.0)
  let rangeK = clamp((metres-250.0)/650.0,0.0,1.0)
  let tail = mod_wop_fc_uniform(key ^ 0x7f4a7c15u)<0.12 ? 1.45 : 1.0
  let scale = motion*rangeK*float(clamp(amount,25,200))*0.01*min(metres,2400.0)*0.001*tail
  let traverse = clamp(abs(crossSpeed)*0.1,0.0,1.5)
  let across = mod_wop_fc_deviate(key ^ 0xb5297a4du)*(4.2+2.0*traverse)
  let vertical = mod_wop_fc_deviate(key ^ 0x85ebca6bu)*(2.15+0.40*traverse)
  return float2(across*risk.x,vertical*risk.y)*scale

// Count only consecutive aligned samples from this contact, never the gap before acquisition.
def public mod_wop_fc_window(var held : float&; aligned, same : bool; dt : float; ms : int) : bool
  if !aligned || !same || dt<=0.0 || dt>0.09
    held = -1.0
  if aligned
    held = held<0.0 ? 0.0 : held+dt
  return ms<=0 || (aligned && held>=float(ms)*0.001)

def public mod_wop_fc_axis(limit, speedKph, angularError, shake : float) : float
  let assisted = limit>0.0 && speedKph<=limit
  let floorK = assisted ? 0.18+0.34*clamp(angularError/0.40,0.0,1.0) : 0.62
  return floorK+(1.30-floorK)*clamp(shake/5.0,0.0,1.0)

