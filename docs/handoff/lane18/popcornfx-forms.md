# How PopcornFX's own small types compile (lane 18, 2026-12-22)

Each form below was confirmed by functions that now compare EQUAL.

- **Vector constructor with an array:** `Vec3(float x, float y, float z) { const float a[3] = { x, y, z }; for (int i = 0; i < 3; ++i) v[i] = a[i]; }`.
  This is where the "stack cookie with no buffer in sight" comes from (274 open functions have one), and the `movss [rsp+8]; mov eax,[rsp+8]` round trip.
  Members are `float v[3]`. (0x140F06D70, 0x14105E090)
- **Vector constructor without it:** `v[0] = x; v[1] = y; v[2] = z;` when the three stores come out one by one and no cookie. (0x140F0C400, 0x140F00400)
- **Min and max of floats:** `_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)))`. Sign: `movss xmm2; minss xmm2,[mem]` where a plain `a < b ? a : b` uses xmm0.
  (0x140FC6D00, 0x1410338F0, 0x141033920)
- **Square root of a float:** `float r; _mm_store_ss(&r, _mm_sqrt_ss(_mm_set_ss(f))); return r;`. Sign: a `movaps xmm0,xmmN` that nothing reads, next to `sqrtss`.
- **Sum of squares:** starts from `float f = 0.0f` (`addss xmm2,xmm4` with xmm4 zero).
- **One value in four lanes:** `_mm_set1_ps(f)` gives `movss xmm0; shufps xmm0,xmm0,0`. (0x14102A540)
- **A vector set to zero through a temporary:** `t = Vec3(0.0f, 0.0f, 0.0f)` with plain x, y, z members gives `unpcklps; movsd` and the third float through `[rsp+8]`. (0x14102A280)
- **`xor eax,eax; mov [field],rax`:** `memset(&field, 0, sizeof(field))`. An array of small objects with a constructor zeroes in a run of its own. (0x14102A220)

## Swap functions of the EnTT storages (2026-12-22 17:00 UTC), released
0x14059C0A0, 0x140577560: with noalias on the string functions 0x140088E90 and 0x14051EDB0 only the early load of the string's storage pointer
(before the allocator is fetched) is missing. A volatile read gives it but is ruled out in the target. Copies of both verified string functions in
the unit (static noinline, with and without noalias) change nothing: their own callees are unknown to the compiler.

## Cube root loops of the vector maths block (2026-12-22 17:45 UTC), held
0x140EBFBD0 (and by its shape 0x140EC58A0, 0x140ECB5A0 and larger ones) is EQUAL when x goes through a swizzle that keeps its lanes,
`_mm_shuffle_ps(x, x, 0xE4)`, before the infinity test and the zero test (simd/140EBFBD0-identity-swizzle.cpp). It makes no instruction; it only
gives the compiler a new temporary, which turns the order of the `andps` operands. About 1,700 other forms (casts, wrapper structs, copies, Abs
taken twice, order of statements) do not give it. Waits for a ruling, since the swizzle does nothing.

## Vector maths streams, solved forms (2026-12-22 17:26 UTC)
- **Integer min/max of n components (0x140EBA3B0 .. 0x140EBA9F0):** scalars by `const int&`, loaded again for the compare and for the select:
  `Select(_mm_cmpgt_epi32(Load(b), Load(a)), Load(a), Load(b))`; max uses `_mm_cmplt_epi32(Load(b), Load(a))`. n = 4 needs `for (unsigned int i = 0; i < 4; ++i)`.
- **Cube roots (six submitted):** `IsInf`/`IsZero` helpers whose argument goes through `_mm_shuffle_ps(v, v, 0xE4)`; loop over byte offsets
  `for (unsigned long long nOffset = 0; nOffset < sizeof(float) * n; nOffset += sizeof(float))` in a forceinline strided helper, `nCount` 64-bit in the
  function and 32-bit in the helper. The n = 1 versions (0x140EBAEC0, 0x140EBAD70) are still one register swap away.
- **Reciprocal square root, n = 4:** same source as n = 1..3, loop or unrolled.

## Vector maths, open puzzles (2026-12-22 18:10 UTC)
- **Fast exp and exp2 (0x140EBE1F0, 0x140EBDFB0, 0x140EC9190, 0x140EC8EE0 and 12 more by shape):** the arithmetic is exact (simd/*-count-load.cpp). Left: the
  original loads nCount into r8d before the compare of the output stride; ours loads it in each branch. About 5,000 forms of the opening tried
  (64-bit count, wrappers, order, else/return, switch, goto, do/while). A 64-bit count loads it early but adds `mov edx, eax`.
- **Packed forms, shape:** `pEnd16 = pDst + nCount; pEnd = pEnd16;` `if ((((unsigned char)pSrc | (unsigned char)pDst) & 0xF) == 0) { pEnd16 -= 16; while (pDst <= pEnd16) ... }`
  then `while (pDst <= pEnd - 4)`, then one value at a time. Only the four-at-a-time body's register order is open (0x140ED5DD0, simd/140ED5DD0-packed.cpp).
- **0x140EBF5A0:** infinity comes from `movd xmm0, eax; movdqa [rsp], xmm0; movss xmm8, [rsp]`. Every way of reading a float out of the integer vector that was tried is
  folded into the register.

## Packed functions, solved shape (2026-12-22 22:50 UTC)
- **Values live in arrays, moved in three steps, then stored as one block:** `__m128 a[3], b[3], r[3];` load all of a, load all of b (`_mm_load_ps`, aligned), `r[k] = Op(a[k], b[k])`,
  then `*(Block*)pDest = *(const Block*)r;`. Written out, not in a loop. One value for b: load it once before the loop with `_mm_loadu_ps`. (0x140ED1D10, 0x140ED1ED0: three of four loops exact)
- **Changed in place:** `Block t = *(const Block*)pSrc; Op(t.v[0]); ... *(Block*)pDst = t;` (0x140ED5DD0, submitted)
- **Four at a time, not aligned:** `__m128 a[1], b[1];` with `_mm_loadu_ps`, store `_mm_storeu_si128`; an array of one gives other registers than a plain variable.
- **The function is a thin wrapper** round a forceinline one with the same parameters by value: that settles the pointer registers.
- **Packed cube root 0x140ED2B70:** loop over `r[i] = Op(_mm_loadu_ps(pSrc)); pSrc += 4;`, then a store loop; the one-value loop copies a `struct One { float f; }`. Two register choices left.
- **Arrays of one drive the operand order (2026-12-22 23:40 UTC):** `__m128 x[1]` instead of `__m128 x` changes which operand of a commutative instruction becomes the destination, and which value is
  copied. For the packed reciprocal square root it halved the distance (247 to 123), for the packed cube root arrays for infinity, y and r (not x, masks) gave all the xmm registers.
- **Chained loops:** `Six(dst, src, end) -> Four(dst, src, end) -> One(dst, src, end)`, each forceinline with pointers by value, is what makes the compiler unroll the middle loop by four
  (`cmp rax, 0x40; jb`), as in 0x140ED2270. One function with all loops does not. The middle one takes `const float*& pSrc`, which keeps `[rdx + 0x10]` instead of `[rax + rcx + 0x10]`.
- 0x140ED2270: simd/140ED2270-operand-order-left.cpp, only the destination of the two compares differs. 0x140ED2B70: one `movaps/andps` pair (x should be copied, not infinity) in the
  four-at-a-time body, and two constants' registers in the last loop.
- 0x140EB0E20 matched with `v[4], r[4]` and a block copy of three.
- **0x140ED5F90 (repeat one value over a vector):** all loops exact; the short one-at-a-time loops write `*pDst++ = f` in an inner loop of N, else the compiler unrolls them. Last shuffle of a body is
  taken directly in the store, the others through an array. Only the registers of the opening (decoding of the two register words) are left. Source simd/140ED5F90-opening-registers-left.cpp.
