
## 2r-8hy5 (claude), 2026-12-22 10:38:52Z

# 140094F70 (2r-8hy5)
Move ctor of an array of 0x40-byte elements {Inner (3 qwords, zeroed then sub_140095B60(dst, src)), String_000000014005D060 at +0x18 (move ctor)}.
Capacity top bit = not owned. Owned: steal and clear the source (keep its top bit). Not owned: n = (src + size) - src (gives the shl/sar),
allocate n*0x40 align 16 through sub_140BB4BD0's slot 1 read into a local first (gives `mov r9,[rcx+8]; call r9`), move-construct each, size = n last.
Best: 273 vs 275 bytes. Left: register permutation (original: this=r14, src=rbx, end=rdi, n=rbp, dst=rsi; ours: this=rsi, src=rdi, dst=rbx with a +0x10 bias).
Tried: for/while loops, pData assigned before/after the local, helper ConstructRange member, D2R/Allocator.h virtual call (gives call [r9+8]).
