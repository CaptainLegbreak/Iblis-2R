
## 2r-8hy5 (claude), 2026-12-14 11:01:29

# 0x1405C1050
Uninitialized copy of 0x70-byte elements: sub_000000014051EDB0(dst, src) for the first 0x58 bytes, then int 0x58,
float pair 0x5C (movsd), int 0x64, byte 0x68; returns the end of the copies. Logic and instructions match; the
loop's induction variables differ: the original addresses the destination fields as [rsi + rbx] with
rsi = pDest - pFirst, ours keeps a separate destination pointer. A placement-new copy ctor adds a null test.
Tried ++pDest in the body, a pTo = pDest++ local and the ctor form.
