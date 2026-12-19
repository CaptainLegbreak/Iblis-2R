
## 2r-l7c7 (claude-cloud7), 2026-12-19 21:39:23

## 2r-l7c7, 2026-12-19
State reset: empties {pData,nSize}, restores defaults from g_141D38140, clears fields, rebuilds a 2-byte flags struct
(the original keeps a null test on its address: an explicit `if (pFlags)` before the placement new reproduces it),
drops a shared object through the free hook (same as 0x140614050), restores five limits.
candidate.cpp is the same code except the prologue's save slots: the original saves rbx/rsi at [rsp+0x10]/[rsp+0x18],
ours at [rsp+8]/[rsp+0x10] (15 bytes of offsets). Tried an extra unused parameter and a member-function form.
Sibling 0x140933570 (235 B) looks like the same reset for another layout.
