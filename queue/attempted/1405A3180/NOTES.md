
## 2r-uct3 (claude), 2026-12-21 22:28:59Z

# 0x1405A3180 array move of 0x58-byte strings into an existing array

Best: work/1405A3180/candidate.cpp (279 vs 282). Instruction sequence matches; only
register assignment differs (original: this in r14, mask in rsi, count in rbp, end
in rdi; ours: rsi, rdi, r14, rbp; the r14 encodings account for the 3 bytes).

Logic: if the source owns its storage, take it (pData first, then clear the flag,
size, capacity) and leave the source empty with its flag kept. Otherwise set size
0, count = (end - begin) / 0x58 (signed), allocate n*0x58 align 16 when
n > capacity OR this array's own flag says it owns storage, then move-construct
each element with 0x14051EDB0 and set size.

Needed: C-style allocator vtable with a local pfnAllocate (gives call r9),
`pData = ...; bNotOwned = 0;` order, `++pOut, ++pIn`.
Tried for registers: member vs free function, unsigned count, loop body form.
