
## 2r-l11q (claude), 2026-12-22 08:29:16Z

# 0x14143C980 (2r-l11q)
Reports a read state to the reader's callback (slot 1 of the callable at +0x40) with `{bool bMore, int nState}` and a
byte vector; in state 3 the unread bytes `pBuffer(+0x90)[nPosition(+0xB0)..nEnd(+0xA8))` are inserted into it first.
best.cpp has the right size and every instruction but the argument setup of the gap call 0x140105660 (41 bytes): the
original loads pBuffer into rcx, switches from rcx to rbp for `this` at once and zeroes r8 early; ours loads it into r8.
What decided the rest: `bMore = nState == 0 || nState == 1 || nState == 2;` after the block (a range test or an if/else
becomes setbe), and Insert() with memcpy of the assigned part and a byte loop for the raw part.
Tried: 72 combinations of the insert arguments, the gap call as a free function, a method, a method that returns the
range, an offset return, C++17, and 900 automatic edits.
