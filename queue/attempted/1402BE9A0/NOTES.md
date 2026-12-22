
## 2r-m14k (claude), 2026-12-22 10:07:32Z

Same family as 0x140267C40, 0x14111A8F0 and 0x1402A4360 (move-assign of an array, 76-byte elements): every instruction is right, only `this` (rsi in the image, rdi here)
and the end pointer are swapped. Extra checks of the range, empty destroy loops and counts recomputed from the pointers change nothing.
