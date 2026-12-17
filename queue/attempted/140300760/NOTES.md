
## 2r-lanes0709-esk (esk), 2026-12-17 02:31:44

Five compiles: ordinary Compare helper remained outlined71B; forceinline277B; expected-value updated CAS and signed type plus representation comparison316B (comparison model discarded); direct scalar equality near281 but relocation schedule misaligned; two-pointer Hold acquisition279B. Current279vs281. Specific observed release prefix retains control pointer even after increment-if-live failure, unlike std::weak_ptr lock; labelled explicit observed model only. Native keeps first/second unit RDX/R8 then stateR9/sentinelESI and desiredEDI; source uses different volatile and RSI/RDI allocation, failed acquisition folds comparison to false. No general shared-pointer fidelity claim; no synthetic padding/saves.
