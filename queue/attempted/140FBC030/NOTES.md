
## 2r-cl07 (claude), 2026-12-22 06:22:57Z

# 0x140FBC030 notes (2r-cl07, Dec 22)

A member of the hand-vectorised "value run" family (list {data, count +8, expanded flag +0xC}): when the run is not expanded, the result is the stored value combined count times. Otherwise there are three SSE accumulators over 48-byte steps, a masked tail from g_1415E9BA0, then a lane reduction, returned through the hidden result pointer.

Not attempted: the family has about 10 attempted members (0x140FB8F60, 0x140FBB800, 0x140FBBE50/0x140FBC140, 0x140FBBF40, ...) and none is matched. The best are a few bytes off on scheduling or a stack-slot result. Port from the closest best.cpp once one of them is solved. For 0x140FBC030 (sums of 12-byte int triples) that is 0x140FBBE50's best.cpp (Int4) or 0x140FBBF40's (int pairs).

## 2r-m14k (claude), 2026-12-22 09:08:02Z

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
Left here: the last three shuffles only: the original copies the second register before its shuffle, ours shuffles in place
