
## 2r-lym7 (claude), 2026-12-12 22:47:51

# Open cmp/jl free family (docs/MATCHING_LESSONS.md "Open")

Global buffer free that tests the capacity with `cmp qword [cap],0; jl`. Best source gives the right order
plus the known unreachable `mov rbx,[rsp+20h]` (63 B vs 58 B).

Also tried here, all 63 B or worse: a 63-bit/1-bit bitfield flag (72 B), `cap >> 63` (72 B),
reading the pointer before the test (52 B, rbx pushed), `return` of the void Free call, a ternary,
and a `while (...) { ...; break; }` block.
The same shape matches when a call precedes the test (0x14132B890), because rbx is then saved in the prologue.
