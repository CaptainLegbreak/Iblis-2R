
## 2r-lanes0709-esk (esk), 2026-12-17 12:09:18

WINDDOWN checkpoint:3 scratch probes all323/299 B (complete actual27D6D0 getter inlined; forceinline release/CAS/destructor/Slot; C++17). Source CAS, both release paths, fallbackobject/slots/id/loop BODY matches native operation/register sequence, main loop begins ours30 vs native20 and later instructionoffset delta16. Native pushesRBP/RSI/R14 with oneRBXhome; source savesRBX/RBP/RSI inhomes andpushesR14, causing extra8B init/8B epilogue andloopalignment delta. Body arithmetic/atomic order/registers preserved; owner should review frame-save/prologue normalization, not claimed automaticgap fix. RestoredC++14 directive-free source, same tested body. No newcompiles afterwinddown.
