
## 2r-lanes0709-esk (esk), 2026-12-17 08:05:54

Three probes229/228/227 vsnative248. Correct charges accessor emits redundant ADD RAX,50/JE and versioned row calls. Native prezerosEBX, keepsstateEBX across row getter; source only initializes stateECX at later valid-row point, so saves two fewer NV registers and changes early-zero epilogue. Hoisting state0 to caller and meaningful GetCharges out-state assignment inert. Restored best229 source. No claim of19 actual differing bytes (length difference only). State0 paths and clamp1..3/bytefallback behavior modeled faithfully.
