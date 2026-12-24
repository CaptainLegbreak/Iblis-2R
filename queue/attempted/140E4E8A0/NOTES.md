
## 2r-8hpw (claude), 2026-12-19 23:56:26

# 0x140E4E8A0: cube root of |x| over a float array

What the code is: an aligned 4x16-float loop (only when both pointers are 16-byte aligned), a 4-float loop,
then a scalar tail. Each vector: x = |v|; estimate y from `pmulhuw` by 0xAAAB, `psrld 1`, `paddd` 0x2A508935;
one Newton step `(x * rcp(y*y) + 2y) * 1/3`; zero gives 0, inf/nan gives inf. The scalar tail takes |x| with
`pslld 1; psrld 1`, broadcasts it for `pmulhuw`, reads inf from a writable .bss float (0x141F78F58) every
iteration, and clears with a xor against all-ones.

Closest structure (best.cpp): abs mask and inf as non-const `extern __m128` globals (the original reloads them in
the loop; 1/3, 0xAAAB and 0x2A508935 as `_mm_set1` constants, which it hoists), the helper ordered estimate,
special test, zero test, rcp, special value; the 4x body computing four results into an array, then four stores.

Still different: the original keeps pDst/pSrc in rcx/rdx and pEnd in r9 (r8 = pEnd - 16); ours copies the
parameters to r8/r9 and puts pEnd in r10, and the 4x body is scheduled differently (register numbering and
interleave). Four explicit result locals hoist every load to the top (988 B); storing inside the helper gives no
interleave at all (764 B). Same problem family as 0x140E4DA40 (an SIMD kernel next to it).
