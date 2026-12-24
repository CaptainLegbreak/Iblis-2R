
## 2r-7a4c (claude), 2026-12-22 09:46:36Z

# 140776040 open-addressed hash lookup (murmur3 via 1407762A0, triangular probing, tombstone g_141C49094)

best.cpp (candidate.cpp) has the logic and block order: empty capacity or a negative non-tombstone slot returns &g_141C49090; a live slot's entry is pool->pages[v >> 7][v & 0x7F] (16-byte entries) compared by 140774F60; on a match, &slot unless the slot equals g_141C48F60.
Left (198 vs 219 bytes): register roles and the loop body. The original keeps the slot as a byte offset (`lea r14,[rdi*4]` at the loop top, `lea rax,[r14+rbp]` on return) with an 8-byte loop-alignment nop; ours keeps a slot pointer (`lea rsi,[r15+rbx*4]`) and different registers. Tried a slot-pointer local, the hash in its own local, an explicit byte offset.
