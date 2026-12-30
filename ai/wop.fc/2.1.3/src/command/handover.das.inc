// A new fast teammate can take an existing rush order after a staggered spawn.
// The driver being relieved keeps the same objective. Never pull a lead off a different cap.
[never_inline]
def public wc210_handover(var board:WcBoard&; elapsed:float) : int
  if elapsed<0.0 || elapsed>18.0 || board.phase!=1
    return 0
  var changed = 0
  for c in range(3)
    if board.valid[c]==0 || board.owners[c]==board.team
      continue
    var lead = -1
    var best = -1
    var leadTime = 0.0
    var first = 1.0e6
    for i in range(board.count)
      assume car = board.rows[i]
      if car.goal!=c || car.pace<=0.0
        continue
      let cost = wc210_eta(max(car.travel[c],car.dist[c]),car.pace,car.accel)
      if car.duty==WC_CAPTURE
        lead = i
        leadTime = cost
      elif cost<first && (car.duty==WC_LINE || car.duty==WC_FLANK) && car.role!=3
        first = cost
        best = i
    if lead<0 || best<0 || first+7.0>=leadTime || board.rows[lead].dist[c]<220.0
      continue
    if board.rows[best].pace < board.rows[lead].pace*1.14
      continue
    board.rows[lead].duty = WC_LINE
    board.rows[best].duty = WC_CAPTURE
    changed++
  return changed
