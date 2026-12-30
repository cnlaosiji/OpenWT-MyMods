let fc = wopFc.load(selectedSide)
      g_entity_mgr.createEntity("openwt_ai_config_request+mod_wop_fc_config", {
        wop_fc__flags = wopFc.mask(fc), wop_fc__canopy = fc.canopy, wop_fc__rolling = fc.rolling, wop_fc__hold = fc.hold, wop_fc__first = fc.first,
        wop_fc__fov = fc.fov, wop_fc__sweep = fc.sweep, wop_fc__scope = fc.scope,
        wop_fc__identify = fc.identify, wop_fc__ridgeAt = fc.ridgeAt, wop_fc__ridge = fc.ridge,
        wop_fc__locate = fc.locate, wop_fc__bearing = fc.bearing,
        wop_fc__far = fc.far, wop_fc__laser = fc.laser,
        wop_fc__cover = fc.cover, wop_fc__start = fc.start, wop_fc__error = fc.error,