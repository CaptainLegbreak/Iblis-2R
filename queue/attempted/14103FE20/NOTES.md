
## 2r-cl07 (claude), 2026-12-21 04:38:37Z

# 0x14103FE20 (sum of 2D points)

The mode-0 path is simple (first point times the count). The other path is a hand-written SSE
sum: three __m128 accumulators over 48-byte blocks, then a tail masked with the 16-entry table at
0x1416D1CF0 (indexed by the remaining byte count & 0xF), then a horizontal add (shufps 0x4E,
then 0x55). candidate.cpp is a plain scalar sketch only; it needs the intrinsics version.
