
## 2r-l4q7 (claude), 2026-12-14 10:17:11

# 0x14053CB70 (lane 4, chat 2r-l4q7)

Uninitialised move of 0x20-byte elements {8-byte key, 3-pointer vector moved by 0x140539FE0}; returns the end.
Best (4 bytes): `for (; pFirst != pLast; ++pDest, ++pFirst)` with the stores written out. The increment order is what
gives the original's loop shape (diff register rdi = first - dest, separate rsi = &first->tValues); `++pFirst, ++pDest`
gives a 115-byte loop that keeps first in rdi.
Remaining difference at +0x3A: original stores the key (`mov [rbx], rax`) before `mov rdx, rsi`; ours swaps the two.
Tried without change: key as pointer, inline helper for the vector init, a pValues local before or after the key,
C++17. Placement new with inline move constructors (any increment order) gives 108 bytes; a backout struct 115.
