
## 2r-8hpw (claude), 2026-12-21 17:30:16Z

# 0x140E94630 (SSE sibling of verified 0x140E94C90, writing 12 dwords per source)

What it does:
- pTable = *ppOffsets is loaded before the `test r8b, 7`.
- Aligned path:
  - Four offset vectors are loaded with `_mm_loadu_ps` from a[0], a[2], a[6] and a[8].
  - `pEnd -= 12` (done in place on the pEnd register).
  - The first source is written as two movss (element 0, then shuffle 0x99) and two streams at +8 and +0x18.
    tLast = v + off3 is kept.
  - The loop streams shuffle(tLast, v + off0, 0x4E), v + off1 and v + off2.
  - After the loop come elements 2 and 3 of tLast as two movss, then sfence.
- Unaligned path: `if (pOut < pEnd)` loads six qwords of the table, then do/while writes 6 qwords
  `q + ((v << 32) | v)`.

best.cpp: the dataflow is right. Computing all four sums before the stores gets the SIMD part close.

What differs:
- The original keeps pEnd in r10, while ours uses r9 (nCount's register). This shifts the scalar path's registers
  (the original uses r11, rbx, rdi, rsi, r14, r15 for the qwords and r9 for pSource; ours uses r10, r11, rbx, rdi,
  rsi, rbp). The sibling 0x140E94AD0 has the same pEnd-in-r10 difference, so one cause probably explains both.
- The original copies before two shuffles where ours shuffles in place:
  - `movaps xmm0, xmm3; shufps xmm0, xmm3, 0x99` for the second movss.
  - `movaps xmm1, xmm4` before streaming the 0x4E shuffle.
  - The loop loads the value through eax (`mov eax, [rcx]; movd xmm3, eax`), where ours uses a direct movd.

Tried: q + nPair versus nPair + q (no change); for versus if/do-while for the tail (if/do-while is closer).
