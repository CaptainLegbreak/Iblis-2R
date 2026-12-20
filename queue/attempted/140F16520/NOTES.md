
## 2r-8hpw (claude), 2026-12-20 00:10:56

# 0x140F16520: SSE atan2 over float arrays

Signature: (const float* pY, const float* pX, float* pOut, unsigned int nCount). A 4-wide loop while
pOut <= pEnd - 4, then a scalar tail while pOut < pEnd. atan2 = (atan(q) & (x != 0)) + ((s + (s & (x != 0))) & (x <= 0)),
s = (sign(y) | pi/2); atan(q) is a degree-7 odd polynomial (1, -0.3257016, 0.1534300, -0.0423302) on z, where
z = q when |q| <= 1, else a Newton-refined reciprocal of -q (rcp plus one step guarded by rcp != 0 and -q != 0),
plus an offset of +-pi/2 (sign from q <= 1).

What matches:
- Prologue, epilogue, frame, both loop structures and pointer arithmetic.
- Scalar tail constant setup matches exactly once the main zero is _mm_set_ss(0.0f) and the reciprocal's zero is a
  separate _mm_setzero_ps() (the original has two zeros there: xmm10 copied from xmm0, and xmm11).
- Vector constants: the absolute mask loads with movaps (a float-typed 16-byte constant, here a static array read
  with _mm_load_ps); the sign mask loads with movdqa (_mm_set1_epi32). c3 is not hoisted in the original.
- Scalar abs is pslld/psrld by 1; scalar "not small" is xor with an all-ones constant then and; vector uses andnps.

What differs (both loops, same cause):
- The original computes s = (sign & y) | pi/2 late, after the reciprocal; in the vector loop it re-reads y from
  memory (andps xmm1, [rcx]) instead of keeping it. Ours always schedules s right after the loads (filling the div
  latency), which costs one more temporary register: the vector loop then hoists one constant fewer (c2) and all
  registers shift by one. Moving the statement later in the source, a second load (_mm_load_ps, a __m128 deref)
  and building s inside the final expression changed nothing: the scheduler hoists it anyway.
- Next idea: write it through a small SIMD wrapper type or helper functions (Select, Reciprocal, CopySign), the
  way a math library would, so the expression trees reach the scheduler in a different shape.
