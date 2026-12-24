
## 2r-8hpw (claude), 2026-12-19 22:47:46

# 0x140C1F850 notes

Shape found (best.cpp): case order in source is 4, 3, 6, then 0/1/2 (layout follows it); the five codes are
appended by an inline helper with nested ifs, unrolled; type 1/2 checks read g into a local first.

Remaining differences:
1. Code bytes: the original recomputes each shift for the store (`mov eax,ecx; shr eax,8; cmp al,20h` then again
   `mov eax,ecx; shr eax,8; mov [rdx],al`). Any version where the test and the store use the same expression gets
   CSE'd into one shift. Only a signed test `(char)(nCode >> 8)` on an `int` with an unsigned store
   `(char)((unsigned)nCode >> 8)` gives the exact structure, but the test then uses sar instead of shr.
   Tried and CSE'd: `& 0xFF` tests, `(unsigned char)` tests or stores, 64-bit test, `/ 256` store, a union, a
   4-char struct by value. Loops (variable shift, `nCode >>= 8`, char index with break) are not unrolled.
2. Option case of type 1: original keeps g in r9d and bMark in edx (`xor edx,edx; cmp [rcx+14h],edx;
   cmovne edx,r9d`); ours selects into eax and moves to edx, so the jump-table base lands in r9 instead of r10.
   Tried `bMark = nOption ? bEnabled : 0` with separate locals in both orders, and if/else (worse).
