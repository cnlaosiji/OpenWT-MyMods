// GC102-044. Only a short Route B heading request. 0 keeps stock behaviour,
// -1 leaves the unsafe combat turn to ordinary navigation, 1 publishes a pivot.
[never_inline]
def private wc044_turn(unit : Unit const?; ctx : AiModNavCtx const&; target : EntityId; var heading : float&) : int
  let slot = ctx.slot
  assume st = g_aimod_states[slot]
  let lim = st.servoLimits
  if (!st.servoLimitsReady || lim.x!= -30.0 || lim.y!=30.0 || unit==null ||
      to_lower(get_string(ctx.eid,"unit__className",""))!="tankmodels/us_m56_scorpion" ||
      !aimod_slot_uses_route_b(slot) || !g_udk_phys_caps[slot].isTracked || !g_udk_phys_caps[slot].canPivot)
    return 0
  let age = ctx.now-st.lastVisualTargetAt
  if (st.lastVisualTargetEid!=target || st.reactionTarget!=target || st.fireSampleTarget!=target ||
      !st.contactGround || (st.lastInfoMask & 1)==0 || !(age>=0.0 && age<=0.50) ||
      !aimod_is_finite_v3(st.lastVisualTargetPos) || !aimod_is_finite_v3(ctx.myFwd))
    return 0
  let delta = st.lastVisualTargetPos-ctx.myPos
  let span = length(delta.xz)
  if !(span>=6.0 && span<=350.0 && length_sq(ctx.myFwd.xz)>0.90)
    return 0
  let yaw = atan2(ctx.myFwd.z,ctx.myFwd.x)
  let diff = atan2(delta.z,delta.x)-yaw
  let err = atan2(sin(diff),cos(diff))
  if abs(err)*57.29578<=lim.y+2.0
    return 0
  if (!(ctx.now>=st.reactionReadyAt && st.reactionReadyAt>=0.0) || !wc_guard_mobile(ctx) ||
      !wc_guard_room(ctx,ctx.myPos) || !(ctx.halfLength>=1.5 && ctx.halfWidth>=0.7))
    return -1
  let eye = ctx.myPos+float3(0.0,1.5,0.0)
  let fix = st.lastVisualTargetPos
  let reach = length(fix-eye)
  let ray = (fix-eye)/reach
  if (rayhit_smoke_occluders(eye,fix) || wc046_blocked(slot,ctx.eid,target,eye,fix,ctx.now) || aimod_ray_blocked_by_hard_cover(eye,ray,reach-0.5) ||
      wc_friend_blocked(ctx.eid,ctx.myEffTeam,eye,ray,reach,wc_frameAt))
    return -1
  // Check the nose and tail at half and full step. No translational waypoint.
  let step = clamp(err,-0.42,0.42)
  for k in range(2)
    let angle = yaw+step*(k==0 ? 0.5 : 1.0)
    let forward = float3(cos(angle),0.0,sin(angle))
    let side = float3(-forward.z,0.0,forward.x)
    for i in range(4)
      let corner = ctx.myPos+forward*(i<2 ? ctx.halfLength : -ctx.halfLength)+side*(i%2==0 ? ctx.halfWidth : -ctx.halfWidth)
      var ground = corner
      if (!aimod_snap_to_ground(corner,ctx.myPos.y,ground) || abs(ground.y-ctx.myPos.y)>0.95 ||
          !das_is_in_battle_area(ground,true,unit.army,0.0,false,false) ||
          aimod_in_enemy_spawn_zone(ground,unit.army,ctx.myEffTeam,ctx.enemySpawnPos,28.0) ||
          aimod_solid_wall_blocked(ctx.myPos,ground,0.45,length(ground-ctx.myPos)+0.45))
        return -1
  heading = yaw+step
  return 1

