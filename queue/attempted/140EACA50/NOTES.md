
## 2r-7a4c (claude), 2026-12-22 06:53:15Z

# 0x140EACA50 (strided float divide: dst[i] = a[i] / b[i], strides in bytes)

Signature as read: (dst, dstStride, count, a, aStride, b, bStride); the end pointer is dst + dstStride*count.
- dstStride 4 and both sources packed: SSE loop (`movups`, `divps`, `movups` store) while dst <= end-16, then one more
  divide of the next four and a switch on the 1-3 floats left (lanes 2, 1, 0 stored with movss/shufps 0xAA, 0x55).
- dstStride 4 and only one source packed: tail call to 0x140EAFA40 (a, b, dst, end) or 0x140EAF9D0 (b, a, dst, end).
  Neither is in names.csv or the queue (paired with 93847's 0x140936B40), so they may need markers added first.
- Otherwise a scalar loop that multiplies the index by each stride every pass (imul in the loop, no unrolling).
candidate.cpp (intrinsics) compiles to 543 bytes: our compiler unrolls and strength-reduces the scalar loop and puts the
one-sided cases first. Not pursued further.

## 2r-9ydx (claude), 2026-12-22 11:03:21Z

# Strided vector kernels 0x140EABB50..0x140EAED40 (10 operations x 1/2/3/4 floats): 2, 3 and 4 floats match; 1 float is one swapped pair away

Start from a submitted sibling (140EACB70 two floats, 140EACCC0 three, 140EACE20 four) and change only the operator and the two helpers.

What settled the last differences:
- `// iblis: std:c++17` and `__builtin_launder(pB)` in the first lane only: turns the divisor's first lane into `[rbx + r8]` (pointer first) and
  stops the unrolling of the outer loop.
- Later lanes in an inner loop that starts from the first lane's own index (`j = 0; { lane 0 } while (++j < N) { lane j }`), offsets held in
  `unsigned long long`: `[ptr + off + 4j]`. With an `unsigned int` offset the same line gives `[off + ptr + 4j]` (used for the destination with two floats).
- Greater / greater-equal: `_mm_cmpgt_ss(a, b)` / `_mm_cmpge_ss(a, b)`, not the swapped less-than: that alone gives xmm0 in every lane and the B-first offsets.
- Add, multiply, equal, not equal in the packed loop: plain `__m128` locals, a then b, `op(b, a)`.
- Four floats, packed loop: `while (pDst <= pLast) { const __m128 a = *(const __m128*)pA; const __m128 b = *(const __m128*)pB; const F4 v = F4(_mm_div_ps(a, b)); pDst += 16; pB += 16; pA += 16; *(__m128*)(pDst - 16) = v.v; }` with Body listing pA before pB (elsewhere pB before pA).

Loops: three floats `for (unsigned int i = 0; i < nCount; ++i) { const unsigned long long ob = i * nBStride; const unsigned long long oa = nAStride * i; const unsigned long long od = (unsigned int)td.s * i; unsigned int j = 0; { *(float*)(td.p + od) = O1(*(const float*)(pA + oa), ((const float*)(__builtin_launder(pB) + ob))[0]); } while (++j < 3) { *(float*)(td.p + (od + j * 4)) = O2(*(const float*)(pA + oa + j * 4), *(const float*)(pB + ob + j * 4)); } }`
four floats `for (unsigned int i = 0; i < nCount; ++i) { const unsigned long long ob = i * nBStride; const unsigned long long oa = nAStride * i; const unsigned long long od = (unsigned int)td.s * i; int j = 0; { { float& z = *(float*)(td.p + od); z = O3(*(const float*)(pA + (oa + 0ull * 4)), *(const float*)(__builtin_launder(pB) + ob)); } } while (++j < 4) { { float& z = *(float*)(td.p + (od + (unsigned long long)j * 4)); z = O3(*(const float*)(pA + oa + j * 4), *((const float*)(pB + ob) + j)); } } }`

One float (288 to 311 bytes, 140EACA50 has the closest source): both reads `volatile` keep the loads apart and give the whole loop. Left is one swapped
pair at +0x25: the original tests nAStride first and holds it in r8d; here whichever is tested first gets esi and the second r8d. A 64-bit
multiply for pEnd gives the original's order but is 64 bits wide. About 40000 variants without effect: all parameter orders of Body and Loop,
structs and references for the strides, bool / int / inline tests in any order, View members for pEnd, inner one-pass loops, launder on either
pointer, nested helpers.
