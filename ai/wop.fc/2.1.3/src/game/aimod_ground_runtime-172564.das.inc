// Neither membership in the enemy roster nor proximity to a cap is a sighting.
// Keep only a frozen, time-limited visual sample from our own team.
[never_inline]
def private wop_cap_contacts(slot, team : int; now : float; pos, center : float3; radius : float; var nearest : float3&) : int
  let share = slot>=0 && (mod_wop_fc_options(EntityId(g_aimod_eids[slot])) & 4096)!=0
  var count = 0
  var best = 1.0e20
  var seen : uint[8]
  for j in range(AIMOD_MAX_BOTS)
    if !g_aimod_used[j] || (!share && j!=slot)
      continue
    assume view = g_aimod_states[j].watch
    if !view.reportTarget || view.reportTeam != team
      continue
    let snap = aimod_find_unit_snapshot(EntityId(g_aimod_eids[j]))
    if snap < 0 || g_aimod_snap[snap].effTeam != team
      continue
    let rangeSq = aimod_xz_dist_sq(view.reportPoint, center)
    if !mod_wop_fc_cap_fix(view.reportTeam, team, now-view.reportAt, aimod_xz_dist_sq(pos,g_aimod_snap[snap].pos),radius*radius,rangeSq)
      continue
    var duplicate = false
    for k in range(count)
      if seen[k] == uint(view.reportTarget)
        duplicate = true
    if duplicate
      continue
    seen[count] = uint(view.reportTarget)
    count++
    let ds = aimod_xz_dist_sq(pos,view.reportPoint)
    if ds < best
      nearest = view.reportPoint
      best = ds
    if count >= 8
      break
  return count

