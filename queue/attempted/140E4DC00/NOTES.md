
## 2r-pty9 (claude), 2026-12-19 23:11:06

# 0x0000000140E4DC00

SSE2 element-wise signed int32 max: dst[i] = max(a[i], b[i]) built from pcmpgtd/pand/pandn/por. Args: dst, a, b, count (unsigned), step (masked with 0x30, bytes added to b per 12 lanes in the non-broadcast loop), bool broadcast (b loaded once). Loops: 12 lanes, then 4, then one at a time via movd.

Best candidate (433 vs 437 bytes) uses `_mm_castps_si128(_mm_loadu_ps(...))` loads and `_mm_storeu_ps` stores in the 12- and 4-lane loops (the original uses movups there), `_mm_storeu_si128` is not needed except the original's 4-lane store is movdqu. Control flow, step masking and the tail loops match. The difference is register allocation: the original reloads `a` from memory as a folded `pand xmm, [rdx]` operand in the broadcast loop and folds `b` from memory in the stepped loop, which needs xmm6/xmm7 saved in a 0x28 frame inside the stepped branch. Plain `*(const __m128i*)` derefs fold operands but turn the loads into movdqu (401 bytes); mixing deref b with loadu_ps a gave 417.
