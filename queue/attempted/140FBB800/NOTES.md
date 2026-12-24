# 0x140FBB800 — per-component count of set masks in a list of int3 masks (SSE)

Best source: candidate.cpp (317 of 323 bytes; logic and the whole SIMD shape agree).

- Same family as 0x140FB8F60 / 0x140FBBA70 (list: data +0, count +8, expanded flag +0xC; 48-byte steps with three
  accumulators; masked tail from the table at 0x1415E9BA0). Here each step is `acc -= srai(loadu_ps(p), 31)`, and the
  fold is shufps 0x4E/0x99 on (a,b), 0x4E on (b,c), 0x39 on c, stored with movsd + psrldq/movd into a 12-byte result
  returned through the hidden pointer.
- Main-loop loads must be `_mm_loadu_ps` cast to integer (movups), not `_mm_loadu_si128` (movdqu); loading the three
  vectors into locals first gives the original's load-then-shift order.
- Remaining:
  - Not-expanded path: original keeps 0 in eax and the count copy in ecx (`cmove ecx, eax`); ours swaps them.
  - Expanded path: original loads the count before the data pointer (p stays in rdx, end in rax/r8); ours loads the
    pointer first (p in rax). Tried count/end computed first, end from `pData + nCount`, constructor return.
- Family: register assignment. Hand back.

## 2r-m14k (claude), 2026-12-22 08:58:30Z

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
Left here: the stream pointer of the loop is in rdx (loaded before the end is computed), ours in rax, and two loads of the uniform case are swapped
