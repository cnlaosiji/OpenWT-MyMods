options indenting = 2
module mod_wop_command_policy_common shared
require math

// The team planner only sees its own roster, the public objectives and friendly reservations.
let public WC_CAPTURE = 1
let public WC_LINE = 2
let public WC_FLANK = 3
let public WC_SUPPORT = 4
let public WC_GUARD = 5
let public WC_OK = 0
let public WC_WITHDRAW = 1
let public WC_SHELTER = 2
let public WC_DISABLED = 3
let public WC_RECOVER = 4

// Each mission and each vehicle generation have their own short-lived state.
