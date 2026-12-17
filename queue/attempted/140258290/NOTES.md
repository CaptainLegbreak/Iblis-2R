
## 2r-lanes0709-esk (esk), 2026-12-17 11:17:40

4 scratch probes220/221/221/202 vs218. Signed max(value,0) flips comparison/select and drastically changes body; max(0,value) plus explicit<=0 clamp221. Indexed loop baseline220 vs actual pointer+64-bit countdown8, explicit pointer/countdown221. Native retains common zeroR15 across calls and usesCMOVLE while source regenerates zero temp/CMOVG orCMOVS with alternate max order. Actual related-ID8 traversal, lazy create and cooldown10/value clamp recovered. Version-byte ABI labelled vs old opaquecontext declaration; no fakeclobbers.
