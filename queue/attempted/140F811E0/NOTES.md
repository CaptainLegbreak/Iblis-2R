
## 2r-8hy5 (claude), 2026-12-21 00:38:32

# 140F811E0 scale float span (2r-8hy5)
out[i] = in[i] * scale; SSE 8 per pass when count >= 8 (pLast = pEnd; pLast -= 8 gives the original's end copy),
then a scalar loop that the original's compiler unrolled by 4 but did not vectorize. Our compiler auto-vectorizes
the scalar tail (354 bytes). Tried while/ref/offset forms; intrinsic _ss tails are not unrolled. Same issue may
apply to sibling SIMD helpers around 0x140F81xxx.
