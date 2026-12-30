
## 2r-l41k (claude), 2026-12-30 16:16:24Z

Complete: candidate.cpp gives the original's instructions; only two registers are swapped. The original keeps pDest in r14 and
nDest in rsi, ours the other way round (11 of 119 instructions, one byte longer in the original for the encoding).
What settled the rest: the second parameter is a struct that the state is written into (that is where the store of rdx to its
home slot comes from), and one inlined Convert() with its own copy of nDest, as in the Debug build.
Tried without effect: const or reference parameters, other orders for the last call, the ends as pointers, the Debug build's
unused "characters read" result.
0x1400C46F0 is the same function for one UTF-16 unit and a buffer of 8 bytes.
