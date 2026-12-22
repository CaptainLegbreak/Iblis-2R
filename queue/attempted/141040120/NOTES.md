
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:15:44Z

# 0x141040120 (lane 2, 2r-s48u) and its Int4 twin 0x141040410
Sum of a value run {pData, nCount +8, bArray +0xC}: when bArray is 0 the result is nCount * pData[0]; otherwise
three SSE accumulators over 48-byte blocks (only when the run holds 12 ints or more), a masked tail using the
lane-mask table 0x1416D1CF0 (full mask at its start, partial mask at ((end - p) & 15) ints), then (b + a) + c.
0x141040120 also adds across lanes (shufps 0x4E, 0xB1) and reads lane 0 back through a 16-byte stack slot.
The result is returned through a hidden pointer (a type with a constructor does this).
Found: write the 12-int test as an int-pointer difference (`pLast - pFirst >= 12`), and read the vectors with
plain derefs so paddd/andps fold their loads. Left (202 vs 228): accumulator registers (original xmm3/4/5,
ours xmm0/2/3), the original copies end into r8 and keeps the cursor in rax, and the lane read goes through
the stack in the original (ours movd; a lane array or union is optimised away). In 0x141040410 the scalar
branch (four imuls) gets SLP-vectorised by our compiler (pmulld with an __isa_available check).

## 2r-m14k (claude), 2026-12-22 09:00:13Z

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
Left here: vector registers right; the pointer is loaded in each arm in the original (ours once, before the test) and the uniform product is imul edx,[rcx]
