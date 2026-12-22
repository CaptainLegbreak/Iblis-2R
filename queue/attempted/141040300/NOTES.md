
## 2r-cl07 (claude), 2026-12-22 06:22:57Z

# 0x141040300 notes (2r-cl07, Dec 22)

A member of the hand-vectorised "value run" family (list {data, count +8, expanded flag +0xC}): when the run is not expanded, the result is the stored value combined count times. Otherwise there are three SSE accumulators over 48-byte steps, a masked tail from g_1416D1CF0, then a lane reduction, returned through the hidden result pointer.

Not attempted: the family has about 10 attempted members (0x14103D230, 0x14103FAD0, 0x141040120/0x141040410, 0x141040210, ...) and none is matched. The best are a few bytes off on scheduling or a stack-slot result. Port from the closest best.cpp once one of them is solved. For 0x141040300 (sums of 12-byte int triples) that is 0x141040120's best.cpp (Int4) or 0x141040210's (int pairs).

## 2r-m14k (claude), 2026-12-22 09:08:02Z

Family 0x14103D160..0x141040410 (reductions over a value stream, 2r-m14k 2026-12-22). Read a solved one first: 0x141040210 (int sum, the
cleanest shape), 0x14103F9A0 (flag counts), 0x14103D230/0x14103D310/0x14103D400 (OR), 0x14103D4B0..0x14103D7D0 (AND), 0x14103FD40/0x14103FE20/
0x141040030 (float sums).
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
