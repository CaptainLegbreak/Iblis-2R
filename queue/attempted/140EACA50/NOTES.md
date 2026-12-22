
## 2r-7a4c (claude), 2026-12-22 06:53:15Z

# 0x140EACA50 (strided float divide: dst[i] = a[i] / b[i], strides in bytes)

Signature as read: (dst, dstStride, count, a, aStride, b, bStride); the end pointer is dst + dstStride*count.
- dstStride 4 and both sources packed: SSE loop (`movups`, `divps`, `movups` store) while dst <= end-16, then one more
  divide of the next four and a switch on the 1-3 floats left (lanes 2, 1, 0 stored with movss/shufps 0xAA, 0x55).
- dstStride 4 and only one source packed: tail call to 0x140EAFA40 (a, b, dst, end) or 0x140EAF9D0 (b, a, dst, end).
  Neither is in names.csv or the queue (paired with 93847's 0x140936B40), so they may need markers added first.
- Otherwise a scalar loop that multiplies the index by each stride every pass (imul in the loop, no unrolling).
candidate.cpp (intrinsics) compiles to 543 bytes: our compiler unrolls and strength-reduces the scalar loop and puts the
one-sided cases first. Not pursued further.
