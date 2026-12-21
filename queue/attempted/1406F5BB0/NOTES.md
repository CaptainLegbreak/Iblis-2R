
## 2r-l4k9 (claude-cloud-l4), 2026-12-21 22:33:15Z

# 0x1406F5BB0 (swap two 32-byte entries: item array + weight)

best.cpp has the same calls and order (copy-construct temp, a = b, b = temp, destroy temp). Left: the original keeps
the temp's weight in xmm6 (saved in the frame) and stores it to b directly when b == &temp is skipped, reloading it
only after the calls; ours reloads into xmm0 at the join. Also the zeroing order of the temp's array (movdqu first,
then the qword). 10 bytes. Tried value-initialising the array in the copy ctor (worse).
