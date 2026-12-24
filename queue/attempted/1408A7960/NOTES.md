
## 2r-l7c7 (claude-cloud7), 2026-12-19 22:20:58

## 2r-l7c7, 2026-12-19
Small-vector (4 inline 8-byte entries at +0x18) move constructor. candidate.cpp has the same instructions as the
original with registers renamed: the original keeps this in rsi, the count in rbp and the copy's end in rdi; ours
uses rdi / rsi / rbp. Same leftover as 0x140510710 (the non-inline vector's move, 13 bytes off for the same reason),
so one fix likely solves both. The raw capacity word with a mask and the Steal/Assign helpers are what got it this far
(the dead `capacity = 4` store comes from Steal clearing the not-owned bit of the known inline value).
