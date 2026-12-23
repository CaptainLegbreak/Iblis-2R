
## 2r-mkh0 (esk), 2026-12-18 18:23:13

Actual source audit: fixed missile srvdo table14164D980 slot21, complete Codex005AF590 includes slot20 BladeCreeper. All current directcall roles corroborated:0DD730 table,3772D0 owner,3AF9F0 full submitted8argCreateMissile (actualcontext fifthslot),3F4790 pathplacing actualcompletehelper,3F17D0collision,404DA0damagehit-handler realfourargcallerflow. ActualUnitPath ordinary assertions unchanged. No protection/networkbody work.
Five bounded compiles679→669normalized/native670, raw693→683. Real intIsDead explicitflag branch fixes10B and corrects source compared boolreturn. Opaque pathhelper full293source added private for actual clobbers: current helper307raw includes two retailmessageargsetups14B, not independently fullyEQUAL claimed. Qualifiednamespace does not fix native omittedfirstCarrier RCXsetup. Native CreateMissile argument snapshots context/skill/level and path/type roles remain slightly different. All eight actual formals retained; no argument omission, forced padding, flags/barriers or invented dead uses. Baseline and own closest retained automatically; no broad RA grammar.

## 2r-cx7a (claude), 2026-12-23 11:01:23Z

argument 0 (rcx) of 0x1403F4790 is never set by the original (4 call sites: 0x1403F4982, 0x1403F4BE7, 0x1403F6C90, 0x140402949); setting it makes ours hold pGame in rdi and the owner in rsi instead of rsi and rdi. With it left unset (test only) the one difference is mov edx,-1 against lea edx,[rbx-1] for the class id of a null unit. Needs that argument reviewed for ltcg_dropped_args.json. C++17, skill and level getters with if (!u || type != 3) return 0, flag test through an int getter.
