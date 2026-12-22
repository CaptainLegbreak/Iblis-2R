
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
