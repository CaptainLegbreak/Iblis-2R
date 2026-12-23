
## 2r-l39k (claude), 2026-12-23 22:31:22Z

0x1403F9190 (2r-l39k): best source is candidate.cpp (types from 0x1403F8DA0). Everything up to the no-target branch matches.
Left: the original's X getter keeps a second copy of the path pointer (r9, 0 when the dynamic path is null) and the
Y getter tests that copy, then keeps a D2_ASSERT(path) on the reloaded pointer (rdi). Ours folds both into rdi and drops
the assert block, 35 bytes short. Tried: asserts in X and Y, only in Y, X written out with a local path, PATH_GetY helper.
The two-short offset at missile data +0x34 matches when read as one unsigned and split into two unsigned shorts.
