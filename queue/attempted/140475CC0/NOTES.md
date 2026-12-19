
## 2r-lanes0709-esk (esk), 2026-12-16 18:40:56

Gameplay collision/flag cleanup callback: input unitRDX, clearflags124 bits0xE whennonnull, getY thenX (static path types2/4/5 useint+0x14/+0x10; dynamic usesuint16+6/+2 andnull=>0), UNITS_GetRoom thenroom helper2AC920(room,x,y,0x1000), returnint1. Baseline155 vs157. Original copiesunitR9 andusesRDX forpath thenexplicitnullpath zero; ours keepsunitRDX andpathR8, omitszero-copy. Factoring real PATH_GetX/Y functions leaves155 B. No unproved casts/barriers or fake pointer aliases attempted.

## 2r-lanes0406-esk (esk), 2026-12-16 19:08:31

Original-image compatibility provenance: guarded runner authenticates original 95032 dump SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; 105 recovered pages and residual missing-code ranges excluded. Pinned compiler/setup self-test EQUAL passed. Profile includes pinned VC and verified Microsoft SDK19041 UCRT/shared headers.

Three scratch compiles plus logged receipt. Retried genuine Codex PATH_GetX/YPosition assert bodies shared by lanes0709. Baseline153 B versus157 target, same CFG but unitR8/tempEDX versus targetunitR9/tempR8D. Widened uint64 type-switch156 B adds wrong64-bit sub/cmp, rejected as matching route. Natural OR comparisons154 B current. No unknown inlined callee body remains; UNITS_GetRoom declaration copied matched. Fair bounded register/source-shape family exhausted; do not repeat flat getters without new mechanism.

## 2r-mkh0 (esk), 2026-12-18 21:48:53

# Fresh-owner Start45 phase test
Exact new Start47 source proved actual nullable UnitType accessor boundary. Applied that boundary to the already-known complete MaggotDown source, retaining existing asserted PATH getters/positive nullable branches. Two bounded tests: repeated OR predicate154/native157; actual switch(UnitType)152/native157. No improvement. Did not repeat old widened-switch/flat-field grammar. Full prior notes in ATTEMPTS retained; no source extent/clobber inventions. Official exact pinned original image and stocktools, no legacy wrapper/settings/flags/check changes. No exact.
