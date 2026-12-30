
// Inspect only this bot's own model, once per life. Unknown plates stay unclassified.
def private wc_plate(hull : DataBlock const&; name : string) : float
  let piece = datablock_get_block_by_name(hull,name)
  if piece == null
    return 0.0
  let mm = datablock_getReal(*piece,"armorThickness",0.0)
  return mm>0.0 && mm<=500.0 ? mm : 0.0

[never_inline]
def private wc_read_kit(unit : Unit const?; model : DataBlock const&; var kit : WcKit&)
  let dp = datablock_get_block_by_name(model,"DamageParts")
  if dp != null
    let hull = datablock_get_block_by_name(*dp,"hull")
    if hull != null
      kit.front = max(wc_plate(*hull,"body_front_dm"),wc_plate(*hull,"superstructure_front_dm"))
      let a = wc_plate(*hull,"body_side_dm")
      let b = wc_plate(*hull,"superstructure_side_dm")
      kit.flank = min(a,b)>0.0 ? min(a,b) : max(a,b)
  let weapons = datablock_get_block_by_name(model,"commonWeapons")
  if weapons == null || unit.weap == null
    return
  for mount in unit.weap.turret
    if int(mount.triggerGroupNo) != int(WeaponTriggerGroups.TRIGGER_GROUP_MACHINE_GUN) || mount.gun == null
      continue
    let trigger = int(mount.triggerNo)
    let weaponIndex = int(mount.weaponIndex)
    var limits = float4(0.0)
    if !aimod_read_gun_limits(model,trigger,weaponIndex,limits)
      continue
    var index = 0
    var rate = float2(0.0)
    datablock_for_each_block(*weapons,"Weapon") <| $(item)
      if get_trigger_no_by_name(datablock_getStr(item,"trigger","")) != trigger
        return
      if index == weaponIndex && datablock_getStr(item,"triggerGroup","") == "machinegun"
        let turret = datablock_get_block_by_name(item,"turret")
        if turret != null
          let head = datablock_getStr(*turret,"head","")
          if starts_with(head,"bone_mg_")
            rate = float2(datablock_getReal(item,"speedYaw",0.0),datablock_getReal(item,"speedPitch",0.0))
      index++
    if rate.x>0.0 && rate.y>0.0 && limits.y>limits.x+5.0 && limits.w>limits.z+2.0
      kit.turretTrigger = trigger
      kit.turretIndex = weaponIndex
      kit.limits = limits
      kit.rate = float2(min(rate.x,90.0),min(rate.y,60.0))
      return

[never_inline]
def private wc_equipment(unit : Unit const?; var kit : WcKit&)
  if kit.ready || unit==null || unit.weap==null
    return
  kit.ready = true
  let cls = to_lower(get_string(unit.eid,"unit__className",""))
  if !starts_with(cls,"tankmodels/") || find(cls,"..")>=0
    return
  kit.pointed = find(cls,"_is_3")>=0 || find(cls,"_is_7")>=0 || find(cls,"_t_10")>=0 || find(cls,"_object_279")>=0
  if unit.modBlk != null
    wc_read_kit(unit,*unit.modBlk,kit)
  if (kit.front<=0.0 || kit.flank<=0.0 || kit.turretTrigger<0) && dd_file_exists("gamedata/units/{cls}.blk")
    using() <| $(var model : DataBlock)
      if datablock_load(model,"gamedata/units/{cls}.blk",DataBlockReadFlag.ROBUST)
        wc_read_kit(unit,model,kit)

