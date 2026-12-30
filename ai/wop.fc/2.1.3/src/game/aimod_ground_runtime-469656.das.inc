  var wopNativeReady = true
  var wopPenalty = 0.0
  if primaryIsGround && !openwt_ai__antiAir
    if contact.wopLaser < 0
      contact.wopLaser = mod_wop_fc_laser(unit__ref.unit) ? 1 : 0
    let factor = mod_wop_fc_factor(bestGroundDist, get_int(eid,"wop_fc__start") ?? 650, contact.wopLaser == 1)
    wopPenalty = mod_wop_fc_spread(eid, wopFlags, factor)
    let mid = primaryTarget.unitTm * primaryTarget.boundingBox.center
    let upper = mid + float3(0.0, max(0.35, primaryTarget.boundingBox.width.y * 0.28), 0.0)
    let covered = (wopFlags & 4) != 0 && mod_wop_fc_blocked(gunPos, mid)
    let sensitivity = mod_wop_fc_sensitivity(eid,wopFlags)
    let nativeLeaf = mod_wop_fc_leaf(gunPos,covered ? upper : mid,sensitivity)
    let visible = bestGroundClearLos && nativeLeaf<1.0 && (!covered || !mod_wop_fc_blocked(gunPos, upper))
    wopPenalty += nativeLeaf*0.55
    let waitTime = mod_wop_fc_wait(eid, wopFlags, bestGroundDist, factor, reactScale, contact.wopLaser == 1, covered) + 0.25*nativeLeaf
    wopNativeReady = mod_wop_fc_ready(contact.wopTarget, contact.wopSince, visible ? targetEid : INVALID_ENTITY_ID, now, waitTime)
