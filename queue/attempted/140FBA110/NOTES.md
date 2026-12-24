
## 2r-m14k (claude), 2026-12-22 08:47:51Z

Family 0x140FB8E90..0x140FBC140 (value-stream reductions, 2r-m14k 2026-12-22): solved shape, byte-equal for
0x140FB8F60, 0x140FB9040, 0x140FB9130 (OR) and 0x140FB91E0, 0x140FB92E0, 0x140FB93E0 (AND). Read one of those sources first.
- `if (!nStride) return *pStream->pData;`, then the three running values set in a loop, THEN the end (`End()` = `Begin() + nCount`, inline
  methods), THEN the start read again. Reading the start once before the test, or before the end, gives other registers.
- pEnd is stepped back 12 lanes before the loop (`p <= pEnd`) and restored after it; the tail handles lanes 8, 4, 0 with a moving mask.
- Integer start values are stored through `*(__m128i*)&v[i]`.
- Width 3 joins as Op(Op(v0, a), Op(b, c)) with c written before b.
Also byte-equal: 0x140FB9500 (AND, width 4), 0x140FBB5C0 and 0x140FBB6D0 (counts set flags; uniform case picks nCount or 0 through an
inline that takes `*pStream->pData` directly), 0x140FBBD60 (float sum; uniform case `Scale(v, (float)nCount)` after `v` is bound).
Integer min/max (0x140FBA110..0x140FBAE40), best so far 402 bytes of 419 on 0x140FBA6C0: __m128i values, Op(a, b) =
or(and(gt(b, a), a), andnot(m, b)) taking its arguments by value, Blend taking `const __m128i&`. In the original the three running values
sit in xmm4..xmm6 and the mask in xmm3 (ours xmm3..xmm5 and xmm6), and the third lane of the loop copies its mask once more.
Tried: __m128 values with casts, pointer casts, loads first, loops over the three lanes, the select's operand orders, a xor select.
