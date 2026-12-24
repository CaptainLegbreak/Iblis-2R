
## 2r-cl07 (claude), 2026-12-21 05:25:25Z

# 0x140FBBC50 notes (2r-cl07)

Sums an array of 3-float vectors (three running SSE sums over 48-byte steps, a masked tail using a mask table at
0x1416D1CD0, then a shuffle reduction), or scales a single vector by the count when the flag at +0xC is clear.
The masked tail and the shuffle reduction look hand-written with intrinsics; not attempted in depth.

## 2r-m14k (claude), 2026-12-22 08:59:57Z

Family 0x140FB8E90..0x140FBC140 (reductions over a value stream, 2r-m14k 2026-12-22). Read a solved one first: 0x140FBBF40 (int sum, the
cleanest shape), 0x140FBB6D0 (flag counts), 0x140FB8F60/0x140FB9040/0x140FB9130 (OR), 0x140FB91E0..0x140FB9500 (AND), 0x140FBBA70/0x140FBBB50/
0x140FBBD60 (float sums).
- `if (!nStride) return <uniform value>;`, then the running values, THEN `pEnd = End()` (`Begin() + nCount`, inline methods), THEN `p = Begin()`.
- The running values are one block of three registers. `Block v = { zero, zero, zero };` against a loop that sets them decides which registers
  they get, and so does the step: `const Block x = *(const Block*)p; for (i < 3) v.r[i] = Op(v.r[i], x.r[i]);` (a copy of 48 bytes).
- pEnd is stepped back 12 lanes before the loop (`p <= pEnd`) and restored after it; the tail does lanes 8, 4, 0 with a moving mask. For
  float operations the first of them is `t = and(vTail, load); vMask = vAll; v2 = Op(v2, t)`, at times through `__m128& a = v.r[2]`.
- Integer start values are stored through `*(__m128i*)&v[i]`.
- Width 3 joins as Op(Op(v0, a), Op(b, c)) with c written before b.
- The uniform case is an inline helper that takes `*pStream->pData` directly (count: Select(flags, Value(n, n), Value(0, 0)) or
  Choose(x, n, 0) with `x == 0 ? b : a`; sum: Scale(v, (float)n)); naming the pointer first changes the load order.
Left here: 10 bytes: the second and third running values have xmm2 and xmm3 swapped
