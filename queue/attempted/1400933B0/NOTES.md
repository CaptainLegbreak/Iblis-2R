
## 2r-lanes0406-esk (esk), 2026-12-16 19:08:40

Original-image compatibility provenance: guarded runner authenticates original 95032 dump SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; 105 recovered pages and residual missing-code ranges excluded. Pinned compiler/setup self-test EQUAL passed. Profile includes pinned VC and verified Microsoft SDK19041 UCRT/shared headers.

Four scratch compiles plus logged receipt. Started actual C++ by-value-payload constructor213 B, found empty payload must zero four u64 storage words as original; true scalar stores265 B retain zeroRSI acrosscalls. Aggregate array zero-init245 B vectorizes incorrectly. Corrected explicit scalar NameLength precheck/do-loop matches required length semantics but branch orientation differs. Current labelled physical-ABI in-place free function264 B. Original emits three LEAs for same folded callback vtable, ours merges all intoone; cannot honestly fake distinct mapped aliases through registry. Prologuehome-save vs PUSH and defaulttag1 store scheduling also remain. See scalar-ctor.cpp and baseline.cpp retained locally; no callee byte unknowns.
