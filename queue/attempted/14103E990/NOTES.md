
## 2r-m14k (claude), 2026-12-22 08:47:37Z

Family 0x14103D160..0x141040410 (value-stream reductions, 2r-m14k 2026-12-22): solved shape, byte-equal for
0x14103D230, 0x14103D310, 0x14103D400 (OR) and 0x14103D4B0, 0x14103D5B0, 0x14103D6B0 (AND). Read one of those sources first.
- `if (!nStride) return *pStream->pData;`, then the three running values set in a loop, THEN the end (`End()` = `Begin() + nCount`, inline
  methods), THEN the start read again. Reading the start once before the test, or before the end, gives other registers.
- pEnd is stepped back 12 lanes before the loop (`p <= pEnd`) and restored after it; the tail handles lanes 8, 4, 0 with a moving mask.
- Integer start values are stored through `*(__m128i*)&v[i]`.
- Width 3 joins as Op(Op(v0, a), Op(b, c)) with c written before b.
Also byte-equal: 0x14103D7D0 (AND, width 4), 0x14103F890 and 0x14103F9A0 (counts set flags; uniform case picks nCount or 0 through an
inline that takes `*pStream->pData` directly), 0x141040030 (float sum; uniform case `Scale(v, (float)nCount)` after `v` is bound).
Integer min/max (0x14103E3E0..0x14103F110), best so far 402 bytes of 419 on 0x14103E990: __m128i values, Op(a, b) =
or(and(gt(b, a), a), andnot(m, b)) taking its arguments by value, Blend taking `const __m128i&`. In the original the three running values
sit in xmm4..xmm6 and the mask in xmm3 (ours xmm3..xmm5 and xmm6), and the third lane of the loop copies its mask once more.
Tried: __m128 values with casts, pointer casts, loads first, loops over the three lanes, the select's operand orders, a xor select.
