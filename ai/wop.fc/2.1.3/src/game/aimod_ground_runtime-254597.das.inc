wop_cap_contacts(slot,ctx.myEffTeam,now,ctx.myPos,capCenter,capRadius+18.0,contestedPos)>0
      // The objective stays inside the circle, with a formation offset toward the reported sector.
      let sector = aimod_xz_normalize(contestedPos-capCenter,ctx.myFwd)
      let reportedSector = capCenter + aimod_rotate_xz(sector,ctx.sideSign*0.23)*max(2.0,capRadius*0.55)
      ctx.destination = aimod_dest_within_combat_envelope(unit, ctx, caps, reportedSector) ? reportedSector : capCenter