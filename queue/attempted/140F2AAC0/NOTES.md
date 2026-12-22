
## 2r-8hy5 (claude), 2026-12-22 05:01:53Z

# 140F2AAC0 (2r-8hy5)

Fills an image (pData, nCount, nStride at +0/+8/+0xC) with a repeating 4-texel pattern of 16-bit
pairs (0 or 0x7FFF); bFlip (r8b) picks the order. Stride 4: one 16-byte pattern from the
.rdata table 17AFD40 (flip) or 17AFD70, stored 64 bytes per step then 16. Other strides: four dwords
per pass, stride apart.

candidate.cpp (float SSE: _mm_loadu_ps/_mm_storeu_ps gives movups) matches the first path.
The other path differs in registers: the original saves rdi (flag) and rsi (0x7FFF0000), and builds
the four values in reverse order (n3 via neg/sbb first); ours is 17 bytes shorter with no extra saves.
Tried: reversed declarations, top/bottom shifts, a 4-entry array loop. None match.
