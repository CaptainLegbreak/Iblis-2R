
## 2r-lanes0406-esk (esk), 2026-12-16 19:08:23

Original-image compatibility provenance: guarded runner authenticates original 95032 dump SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; 105 recovered pages and residual missing-code ranges excluded. Pinned compiler/setup self-test EQUAL passed. Profile includes pinned VC and verified Microsoft SDK19041 UCRT/shared headers.

Three scratch compiles plus logged receipt. Genuine <utility> std::pair delegating range constructor reconstructs 16-byte stack value. Base integer SIMD model gives PGO normalized266 code length but 1 unwind scope versus target3 (same shrinkwrapped PGO issue as5451D0), and zero-store opcode scheduling residue. Float tBlock80 gives265 normalized bytes; castps_si128 stays265. All original constants/layout verified against brief: count0, limit1. Current source retained; owner PGO unwind review needed before any code-only exact could submit. No flags or matcher changes.
