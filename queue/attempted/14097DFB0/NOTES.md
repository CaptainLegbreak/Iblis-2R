
## 2r-l40k (claude), 2026-12-25 00:09:49Z

# 0x14097DFB0 (0x1409F0BC0 in 95032): FreeType 2.9.1 afm_parse_kern_pairs (afmparse.c)

best.cpp is 592 bytes like the original and differs only in where one load sits (13 bytes): the original loads
shared_vals[2].u.i into eax between `mov ecx,[rsp+0x38]` and the index1 store; ours loads it after the index2 store.

What it took:
- FT_NEW_ARRAY through ft_mem_realloc / ft_mem_qrealloc with the direct `memory->alloc` (as 0x1409EC840), no qalloc;
- afm_stream_read_one and afm_stream_read_string (0x1409F04E0, 0x1409F05A0) as `static __declspec(noinline)` copies
  of their verified bodies: the original keeps the stream in rcx across both calls;
- afm_next_key and afm_parser_read_int as static __forceinline;
- in the KPY branch, `FT_Int y = shared_vals[2].u.i; kp->x = 0; kp->y = y;` (stores x then y, and lets the compiler
  hoist the shared load; FreeType's own text duplicates the load).

Tried: reading the value before the index stores (q1, p1, c5/c6) puts the load in the right place but swaps the
registers (value edx/ecx, r stays in eax; the original moves r to edx). __restrict on kp, a function-level r and
shared_vals, ternaries, cmov forms, vecgen vanish, asmclimb 420 s: no change.
