
## 2r-cl07 (claude), 2026-12-22 12:47:41Z

# 0x140648C80

Result: DIFF (358 vs 347). Logic matches: two-circle debug draw whose drawing is compiled out. |a-b| > distance draws the larger circle (vtable +0x30); a == b draws a ring (vtable +0x48); then acosf(|a-b|/distance) splits PI into two arcs, and each arc runs (int)(angle / (PI/16)) + 1 steps of a 33-point segment draw that only calls the debug singleton 0x14085BA30 twice per point.
Blocked by late inlining: the original keeps both arc loops as up-counting `i < n` loops (n in rbp, i in esi/edi), as if the segment draw was inlined after loop optimisation (LTCG). In one unit MSVC inlines it first and turns the arc loops into countdowns (and, with `< n + 1`, negates the step constant), which also changes the frame (two pushes instead of three).
Tried: `i < (int)(x/step) + 1` and `i <= (int)(x/step)`.
