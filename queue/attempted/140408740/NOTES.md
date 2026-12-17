
## 2r-lanes0709-esk (esk), 2026-12-17 04:49:52

NPC dialog callback280B: guarded NPC/player IDs, short NPC switch175/198/202->8,177->1,178->3,199->2,200->4,210->0. Canonical ushort QUESTRECORD key retained. All five bounded source variants276/280B: ternary bool, cached callback result withifassignment, declaration reorder, increment-zero result, C++17. Native saves five nonvolatiles and reuses EAXzero inLEA R9D,[RAX+1]; ours reserves extraRBPzero beforecall and selects different saved roles. Proper switch body/map agrees. Best source retained; no exact claim.
