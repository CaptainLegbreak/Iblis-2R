
## 2r-m14k (claude), 2026-12-22 08:30:11Z

Family 0x14103D160..0x141040410 (value-stream reductions, 2r-m14k 2026-12-22): solved shape, byte-equal for
0x14103D230, 0x14103D310, 0x14103D400 (OR) and 0x14103D4B0, 0x14103D5B0, 0x14103D6B0 (AND). Read one of those sources first.
- `if (!nStride) return *pStream->pData;`, then the three running values set in a loop, THEN the end (`End()` = `Begin() + nCount`, inline
  methods), THEN the start read again. Reading the start once before the test, or before the end, gives other registers.
- pEnd is stepped back 12 lanes before the loop (`p <= pEnd`) and restored after it; the tail handles lanes 8, 4, 0 with a moving mask.
- Integer start values are stored through `*(__m128i*)&v[i]`.
- Width 3 joins as Op(Op(v0, a), Op(b, c)) with c written before b.
Left here: only xmm1 and xmm3 are swapped (the moving mask against the third running value). `else vMask = vTail` instead of the initial copy
gives the original's registers but adds a jump (206 bytes). Tried: every order of the tail's three statements, by-reference masks,
the final shuffles as helpers or with copies, the reduction in one or two helpers.

## 2r-m14k (claude), 2026-12-22 09:10:21Z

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
Left here: 11 bytes, xmm1 and xmm3 swapped (the tail's moving mask against the third running value). 374 more combinations of block/lane steps, tails, joins and start values tried by machine on 2026-12-22, none closer.
