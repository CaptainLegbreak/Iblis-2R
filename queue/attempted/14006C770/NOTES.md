
## 2r-8hy5 (claude), 2026-12-14 04:57:44

# 0x000000014006C770 release notes
Clears flag 0x10000 in Unit::flags (+0x124); for a monster sets flag 4 when sub_0000000140067150(tableIndex, classId) gives stats with bit 2 of byte 5, otherwise sets flag 4 directly; then for a player with g_0000000141DCF25F set and feature 12 not active (sub_00000001400A03E0), tail-calls sub_0000000140090750(12, 0).
candidate.cpp is 125 vs 124 bytes with the same logic. The original keeps the unit type (known zero on that path) in edx across the call to sub_00000001400A03E0 and builds both arguments of the tail call from it (`lea ecx,[rdx+0xc]`, edx as the 0); edx is volatile, so this needs link-time knowledge of the callee (LTCG register knowledge across calls). The stats test is also `movzx; and eax,2` in the original versus our `test byte ptr, 2`.
