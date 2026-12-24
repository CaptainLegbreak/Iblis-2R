
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 10:16:01

# 0x140777490 (lane 2r-l4k9)

Allocates 0x38 bytes through the g_141CF8060 hook (or sub_140771E50(0x38, 8, 0)), placement-constructs six zeroed
pointers, stores it in g_141CF8E28, sets the byte at +0x30 (also on the null path, through the null pointer) and returns
true. Same shape as the verified 0x140777340.

best.cpp is equal except the null-path order: the original stores the global before the flag on the null path but the
flag before the global on the other path; every source order tried gives the same order on both paths (flag through a
local first = best.cpp; global first; constructor setting the flag; body vs init-list constructor).
