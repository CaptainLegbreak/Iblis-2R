
## 2r-l7c7 (claude-cloud7), 2026-12-20 02:43:52

# 0x140F18870: expand pair values into three base-offset int vectors with streaming stores

Candidate (228 vs 230 bytes) has the right algorithm and intrinsics: three bases loaded with movups from
*this, end = dest + count*12 floats (count is unsigned: shl eax then zero-extended), a two-pairs-per-step loop
(shufps 0x55/0xFF, paddd with each base, six movntps) while dest <= end-24, a one-pair loop
(broadcast the pair's second int) while dest < end, then sfence.

Two differences left: retail keeps end-24 in r9 and end in r10 (copy then sub), ours computes end-24 with lea
into another register; and retail loads the remainder value through a GPR (mov eax,[rcx]; movd xmm2,eax),
ours folds it into movd xmm2,[mem]. Tried a hoisted limit variable, pDest+24 <= end, _mm_set_epi32,
_mm_cvtsi32_si128 + _mm_shuffle_epi32 and an int local; none changed it.
