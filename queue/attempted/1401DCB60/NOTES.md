
## 2r-cx7a (claude), 2026-12-23 04:19:41Z

363 of 367 bytes. A member function returning a two-int struct with a constructor through the hidden pointer. Solved: point arithmetic through small Point/PointF helpers (int to float, divide, back to int for both parts before any test). Left at the step: the original reads the cell height (+0x5BC) again in the last compare (cmp edx,[rbp+0x5BC]) and folds +0x63C into the add; ours keeps it in a register, which shifts ebx/ecx/r8. A _ReadWriteBarrier before nRow gives exactly that (363 -> only 6 bytes off, at the lea of +0x49, which the empty loop after nDY + nTitle in this source settles), so a legal way to force the second read should finish it. Tried: ReadOnce, empty loops, writes to the escaped point, member refs, Half copy.

## 2r-cx7a (claude), 2026-12-23 05:22:52Z

Second look, no closer: holding the cell height in a one-member struct (by value and by reference, at either use), __restrict on the grid and taking both quotients at once still share the one load of +0x5BC. State as in the earlier note: a barrier before nRow leaves only the operand order of the lea at +0x49.
