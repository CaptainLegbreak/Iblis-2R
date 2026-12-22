
## 2r-6yyw (claude), 2026-12-22 19:29:47Z

# 0x14100E820 notes

SIMD kernel: for each four-float vector of the source stream, writes -v / dot(v, v) to the destination
(rcpss with one Newton step, masked off when the dot or its estimate is 0; sign mask is the __m128i at
0x1418232E0, loaded with movdqa, so declare it __m128i). Destination stream is {char* p; uint nStride (0x08);
uint nCount (0x0C)}; the end is p + (nCount ? nCount * nStride : 16). Two loops: 32 bytes at a time while
p <= end - 32, then 16 at a time while p < end.

candidate.cpp matches everything but the start: ours copies the byte count with `mov ecx, r8d` and keeps the end
in rcx and end-32 in r8; the image adds pOut straight into r8 (`add r8, rax`) and puts end-32 in rcx. Then the
first loop's two vector registers are swapped (ours a in xmm4, the image's in xmm3). The second loop is equal.
Tried: 32-bit and 64-bit byte counts, the 64-bit cast inside the branch (moves the copy into the branch), a
64-bit multiply, if/else, a named end-32 local, the comparison written the other way round, the two results
kept in locals before the stores, and the dot/reciprocal steps split.
