
## 2r-mkh0 (esk), 2026-12-19 01:52:13

# PATH_UpdateTargetUnit complete primary / six bounded probes

Full primary Path.cpp1677, uniquely established by complete known CalcPath26B2A0 call+116 and target role. All direct calls are retail asserts (opaque). Complete inlined helper source: Path.cpp220/232 UnitXY, Units.cpp1830 UnitIsDoor +1843 orientation, Path.cpp996 AdvanceDoor, PathUtil404 AdvanceTowardsTarget with FOG sin/cos lookup expansion.

Current D2R changes recorded honestly: retain current target coordinates when flags10 +owner monster +cachebyte381; item and door return4 rather than classic2; float-valued dynamic direction at80 is converted toint thenuchar for classic direction LUT; current direction helper rejects tile kind5 at third real retail assert. Null dynamic path returns zero, as known source nullable PATH_GetDirection role. Coordinates/flags/owner/target/callback roles otherwise full source. No unknown callee-body work, protection or networking.

Six grounded source probes: initial classic-style modern port581normalized (missing current UnitDirection tile5 assertion); real current direction assert adds625; common post-door return2 +result-initialized direction627; null-first direction return629; nullable UnitType boundary629 inert; actual speed-byte capture629 inert. Final strongest ordinary full-source model is nullpath629.cpp, restored candidate. No volatile/barriers/fakeuses/omitted args/flags. No EQUAL claim.

Native631B versus ours629normalized. All source-known control arms and actual three assertions align. Remaining differences: main cached target kind ECX/copyEAX versus native R8D/copyECX, speed R8D versus native ECX; this swaps angle setup phase (native CVTTSS2SI then speedcopy/SHL/MOVD sequence). Not merely two differing bytes: multiple operand/schedule bytes, all other normalized instructions match. Native source current-nullpath branch shape restored by literal null-first getter; object non-door return moved after AdvanceDoor/common exit to recover true CFG. Avoid replaying these helper/value/nullable probes without genuinely new source mechanism.
