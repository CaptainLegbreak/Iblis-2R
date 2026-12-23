
## 2r-l31k (claude), 2026-12-23 22:44:53Z

# 0x1401AE790 (2r-l31k, 2026-12-23): sound name by listener distance

Returns (by value, 0x9A-buffer string as 0x1402A5050) the far name (+0xB8/+0xC0) when the length that 0x1408E6770 gives
for the emitter's offset (+0x70, a 16-byte SIMD vector read with X/Y/Z shuffles) is at least settings +0x48
(0x140544FD0), else the middle name (+0x70/+0x78) when at least +0x4C, else the near name (+0x28/+0x30).

Left (best.cpp, 328 of 428 bytes): the original keeps the string's default-construction read-modify-write of the
capacity bitfield (`(cap & 0x800000000000000F) | 0xF | top bit`, reading the return slot) and only then stores
0x800000000000009A; ours folds both into one constant store (tried `*pData = 0` between them and a raw 64-bit store
through a union). The original also hoists that default construction above the second comparison, keeps the distance
in xmm6 and has no stack cookie; ours gets a /GS cookie.
