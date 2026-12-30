ssume viewer = g_aimod_states[slot].watch
        var wcAlong = float3(0.0)
        let wcOptions = mod_wop_fc_options(eid)
        if (wc_epoch!=0u && wc_frameAt==act.curTime && ((wcOptions & 128)==0 ||
            ((wcOptions & 4096)!=0 && !viewer.focus && !viewer.confirmed && (viewer.cueUntil<=viewer.tick || viewer.cuePriority<3))))
          wcAlong = wc212_heading(slot,myEffTeam,uint(eid),float(get_app().usefulTotalTime),unit__ref.unit)
        if wcAlong!=float3(0.0) || (wcOptions & 128)==0 || (!viewer.focus && viewer.cueUntil<viewer.tick && aimod_xz_length(unit__ref.unit.vel)<1.4)
          aimod_apply_idle_phase2_preaim(unit__ref.unit, slot, act.dt, myEffTeam, turretScale,wcAlong