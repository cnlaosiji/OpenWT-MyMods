  wopMount : WopMount = WopMount()
  wopHeld : float = -1.0
  wopAimErr : float2 = float2(0.0)
  wopShake : float2 = float2(0.0)
  wopAimValid : bool = false
  wopSalt : uint = 0u
  wopBlocks : int = 0
  wopMotion : float = 0.0
  wopMotionAt : float = -100.0
  wopRollLogs : int = 0
  watch : WopEyes = WopEyes()

  wopLaser : int = -1
  wopTarget : EntityId = INVALID_ENTITY_ID
  wopSince : float = -100.0
  wopLogged : bool = false
