
## 2r-5d28 (claude), 2026-12-23 00:39:58Z

# 14013DAA0 / 1401E17F0 (2r-5d28, 2026-12-23)
Still 16 bytes, registers only (retail: source pointer rbp with rdi never used, buckets r8, key r9; ours rdi, r9, r8).
Retail skips rdi altogether, so something that needs rdi (a block clear or copy, later turned into plain moves) probably overlaps the source pointer.
Tried: 96 plain operator[] forms with Find() returning a two-pointer iterator (all 508 bytes or further off), 22 ways of clearing the new object
(memset of 8..32 bytes, __stosq/__stosb, value-initialised sub-structs: all but the byte loop share one zero register), 800 random rewrites.
