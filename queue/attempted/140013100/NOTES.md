
## 2r-gg31 (claude), 2026-12-12 22:31:12

Fills eight rows (row pointer + stride) with one 8-byte constant kept in xmm0 (movq load/store).
Only SSE intrinsics give movq: declare __m128i as an intrin_type union and use _mm_loadl_epi64 / _mm_storel_epi64
(a struct of two floats gives movsd or split movss; an int pair or long long goes through rax).
Same length and instructions as the original, but the scheduling differs: the original computes 3*stride into r8
first, loads the constant second, and advances rcx itself (lea rcx,[rcx+rdx*4]) for the second four rows; we put
the second base in rax and load the constant first. Tried: written-out, 2x4 loop, 8-row loop, inline Store4 helper,
hoisted 3*stride local.
