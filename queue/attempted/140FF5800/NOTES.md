
## 2r-7iaq (claude), 2026-12-17 10:25:43

# 0x140FF5800 LCG over a seed array, nSteps outputs per seed

What it does (candidate.cpp is the scalar meaning, verified against the disassembly by reading, not by bytes):
`void f(unsigned nSteps, unsigned** ppOut, {unsigned* pSeeds; unsigned nCount;}* pArray)`: every seed advances
nSteps times, x = x * 0xD0F95 + 0xD19EC3, and pOut[i * nSteps + k] receives seed i after k + 1 steps.
- nSteps 1..4: if-chain, each a seed-major loop with a 4-wide SSE2 body (8 seeds per iteration for 1-3, 12 for 4),
  then a scalar tail. For 1 step the tail stores the seed before the output; for 2-4 the outputs come first and the
  seed last. xmm6..xmm15 are saved only on the 2-4 paths.
- otherwise: `if (nSteps)`, outer loop over steps k (output base *ppOut + k, stride nSteps), inner loop over seeds
  unrolled by 2 plus a 1-element tail.

Why our compile is far off (557 B vs 2279): MSVC does not vectorize the scalar loops at all here, and the original's
vector bodies have no runtime overlap checks and use interleaved stores for 2-4 steps. The multiply is the SSE2
emulation of a 32-bit mullo (pmuludq on the even and the psrldq'd odd lanes, shufps 0x88 then 0xd8), with the
multiplier and increment as two __xmm constants loaded once. That points to hand-written intrinsics (_mm_mul_epu32,
_mm_srli_si128, _mm_shuffle_ps casts, _mm_add_epi32, _mm_storeu_si128 plus shuffles to interleave the outputs),
not to the auto-vectorizer. Next step: write the 1-step case with intrinsics and compare only that block (+0x00..+0xE5).
