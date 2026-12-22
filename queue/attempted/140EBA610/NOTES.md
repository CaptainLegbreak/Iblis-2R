
## 2r-7a4c (claude), 2026-12-22 12:45:41Z

# 0x140EBA610 notes

Component-wise minimum of two streams of 3-int vectors (SSE2 compare-and-select per lane), with a fast path to the contiguous version (0x140ED1D10 / 0x140ED1ED0) when the A stride is 12 and the B stride is 12 or 0 (B splat checked by comparing its three ints).

Closest try: the whole fast path and frame match once the step (-1 when B advances) is computed before the splat check and the splat uses `x = b0==b1 ? x : false; x &= b0==b2;`. Remaining difference: in the loop our select keeps a fourth xmm register (andnot scheduled before and), and pA lands in rbx instead of rdi. Tried cmpgt/cmplt, operand orders, a Select helper and an __m128i-by-value helper; scalar `?:` gives cmov instead.
