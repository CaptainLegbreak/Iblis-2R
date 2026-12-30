
## 2r-cx7a (claude), 2026-12-23 00:41:31Z

455 of 457 bytes, one idiom left: n1C = (nTopology == 1) ? -1 : 0 is mov eax,-1 / cmp [r10],1 / cmove r9d,eax in the original (r9d is the shared zero), ours is setne r9b / dec r9d, and n24 = 0 is then stored earlier. Tried if, switch, both orders, pointers to the two values, float zero, vanishing loops, a table (4.5 but longer), home alias. The volatile reads of dwFlags before the 0x10 and 0x20 tests stand for the reloads the original has there.

## 2r-l38k (claude), 2026-12-30 11:41:55Z

## 2r-l38k, 2026-12-30

455 of 457 bytes; one instruction pair left, in the block for flag 8. The -1 / cmove idiom that stopped the first attempt is solved: n1C is an int in a one-member struct, picked between two const locals (`tNone(-1)`, `tZero(0)`) with `?:`. The late store of nFlags is solved by a one-member struct for the flags, written with `this->nFlags = Flags(this->nFlags.nBits & ~B)`. The reloads before the tests of 0x10 and 0x20 come without volatile from a const copy of the flags in front of each of those two blocks. Left: clearing 8 is `and [mem]` here (or load, and, store with the load inside the block), the original keeps edx from the test of 8 and loads again after the block. A copy of the flags for block 8 moves every register. Tried: 12 ways to test and 12 ways to clear, helpers by reference, empty loops, a running local.
