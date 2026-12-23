
## 2r-l35k (claude), 2026-12-23 22:45:10Z

## 2r-l35k, Dec 23
No Codex pair. Name check: strict form = 2..15 chars, letters plus at most one '-' or '_', first and last a letter
(two std::count_if, the second's bool turned into cmove); else a String from the name's C string, checked by the
virtual Check (slot 1) of a function-local static held in the tagged slot g_0000000141F8D960 (built by
0x1403240D0, destroyed by 0x1415B36C0 through atexit; guard spelled out as in 0x140185AE0).
best.cpp: same instructions in both branches. Left: registers. Ours loads pName->pData once at entry for both
branches (hoisted above `test dl,dl`) and keeps pName in r14 (pushed); the image loads it in each branch (the
else branch straight from rcx) with pName in rsi, the iterator in rdi, the separator count in rbx and the letter
count in rbp. Tried: a reference parameter, else branch first, auto counts, an if chain for the final test.
