from "%appGlobals/clientState/localProfile.nut" import loadLocalAccountSettings, saveLocalAccountSettings
let switches = { blockAir=1, ranging=2, trees=4, firstOn=8, farOn=16, laserOn=32, coverOn=64, humanView=128, sweepOn=256, scopeOn=512, ridgeOn=1024, bearingOn=2048, cuesOn=4096, canopyOn=8192, rollingOn=16384, holdOn=32768 }
let bounds = { first=[0,1200,350], far=[0,2500,900], laser=[0,1500,250], cover=[0,1500,350], start=[300,1500,650], error=[10,150,100], fov=[60,130,100], sweep=[25,150,100], scope=[10,30,16], identify=[30,200,100], ridgeAt=[300,1600,650], ridge=[0,3000,800], locate=[0,2000,550], bearing=[5,35,14], canopy=[50,200,100], rolling=[25,200,100], hold=[50,500,200] }
function checked(key, value) {
  let b = bounds[key]
  if (typeof value != "integer")
    return b[2]
  return value < b[0] ? b[0] : value > b[1] ? b[1] : value
}
function make(src = null) {
  let out = {}
  foreach (key, _bit in switches)
    out[key] <- src?[key] != false
  foreach (key, b in bounds)
    out[key] <- checked(key, src?[key] ?? b[2])
  return out
}
function load(side) {
  let data = make()
  foreach (key, fallback in data)
    data[key] = loadLocalAccountSettings($"wopFireControlV11/{side}/{key}", fallback)
  return make(data)
}
function save(side, data) {
  foreach (key, value in make(data))
    saveLocalAccountSettings($"wopFireControlV11/{side}/{key}", value)
}
function mask(data) {
  local flags = 0
  foreach (key, bit in switches)
    if (data[key])
      flags += bit
  return flags
}
return { switches, bounds, make, load, save, mask, checked }
