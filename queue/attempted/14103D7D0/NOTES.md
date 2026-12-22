
## 2r-cl07 (claude), 2026-12-22 03:47:53Z

Best try (candidate, 218 of 230 bytes): the AND twin of 0x14103D230 (OR of 64-bit masks) over 128-bit masks, returned through the hidden pointer, so no stack round trip. All-ones from _mm_set1_epi32(-1) (MSVC emits the same __xmm@ff.. literal), three accumulators, 48-byte loop, masked tail with ~mask | data, then a & b & c.
- Writing the tail with a temporary per block (t = ones ^ mask; mask = tOnes; acc &= t | load) brings in the xmm6 save and the 0x18 frame like the original.
- Left: the original copies the all-ones into the accumulators with movdqa (integer domain) and keeps ones in xmm4, the running mask in xmm5 and tOnes in xmm6, computing each tail term as movaps xmm0, xmm4; xorps xmm0, xmm5; it also keeps the result pointer in r8 and walks with rcx (ours the other way round), and its tail's last term reuses xmm4.
- Tried: accumulators typed __m128i with cast-wrapped ANDs (260 bytes, worse).
