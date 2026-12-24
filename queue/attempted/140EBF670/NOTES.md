
## 2r-l35k (claude), 2026-12-24 03:35:22Z

# 0x140EBF670 notes (2r-l35k, 2026-12-24)
- Lengths of 1-float vectors, written like the matched 3-float lengths 0x140ECAD70 (Dot from 0.0f, Sqrt via `_mm_sqrt_ss(_mm_set_ss(f))`,
  a strided while loop). That gives the original's `sqrtss xmm1, xmm0` and the hoisted zero. 9 bytes left: the original zero-extends
  the output stride in place (`mov edx, edx`, then `nop dword ptr [rax]`), ours into r9d (`mov r9d, edx`, a longer nop).
- Tried: the increments swapped (moves the difference to the other stride), the result in a local, the source pointer copied first,
  the stride as a 64-bit local (worse), a char* cursor, `nCount * nDstStride`.
