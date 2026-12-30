struct WopEyes
  tick : float = -100.0
  yaw : float = 0.0
  pitch : float = 0.0
  width : float = 100.0
  optic : int = 0
  scanAt : float = -1.0
  glanceUntil : float = -1.0
  glanceYaw : float = 0.0
  glanceSide : float = 1.0
  cycle : uint = 0u
  focus : EntityId = INVALID_ENTITY_ID
  focusAt : float = -100.0
  seenAt : float = -100.0
  seenPoint : float3 = float3(0.0)
  confirmed : bool = false
  upperOnly : bool = false
  firedAt : float = -100.0
  cueAt : float = -100.0
  cueUntil : float = -100.0
  cueYaw : float = 0.0
  cuePitch : float = 0.0
  cuePriority : int = 0
  lastAcoustic : float = -100.0
  lastRadio : float = -100.0
  lastImpact : float = -100.0
  reportAt : float = -100.0
  reportPoint : float3 = float3(0.0)
  reportTarget : EntityId = INVALID_ENTITY_ID
  reportTeam : int = 0
  leafMask : int = 0
  logged : int = 0

struct WopCandidate
  eid : EntityId = INVALID_ENTITY_ID
  point : float3 = float3(0.0)
  distance : float = 0.0
  speed : float = 0.0
  upperOnly : bool = false
  fired : bool = false
  foliage : float = 0.0
  score : float = -10000.0


struct WopMount
  turretNo : int = -1
  hLimit : float = 0.0
  vLimit : float = 0.0
  count : int = 0
  curve : float2[5]

