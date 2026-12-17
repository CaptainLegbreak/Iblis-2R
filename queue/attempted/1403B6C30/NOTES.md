
## 2r-lanes0709-esk (esk), 2026-12-17 11:06:55

3 scratch probes. std::pair<int,int>184/194 passes8B directly; nontrivial copied identity186/194 passes indirectly but adds savedRBX and coalesces field publication into registers; empty-dtor identity184/194. Native stores both identity fields immediately in null/non-null arms, then performs8B load/store atsame stackslot before9-arg callback. Event14 special callback and10-arg ordinary dispatcher ABI recovered. Need actual identity argument construction/copy boundary; original typename unknown, no arbitrary padding/barrier tuning.
