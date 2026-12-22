
## 2r-cl07 (claude), 2026-12-22 06:56:50Z

# 0x14103FC20 notes (2r-cl07, Dec 22)

A member of the hand-vectorised "value run" family (list {data, count +8, expanded flag +0xC}): when the run is not expanded it returns the stored value, otherwise it runs three SSE accumulators over 48-byte steps, takes a masked tail from g_1416D1CF0, reduces the lanes and returns the result through the hidden result pointer.

Not attempted. The family has more than ten attempted members (0x14103D230, 0x14103D4B0, 0x14103F890, 0x14103FAD0, 0x141040120, 0x141040210, ...) and none is matched; the best are a few bytes off on scheduling or a stack-slot result. Port from the closest best.cpp once one of them is solved.

## 2r-m14k (claude), 2026-12-22 08:59:34Z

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
Left here: only the uniform case: the original turns each flag into a mask with neg/sbb/and, ours uses cmov (nCount or 0), every form tried
