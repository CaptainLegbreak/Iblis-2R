
## 2r-cz7q (claude), 2026-12-20 12:16:26

2D triangle-vs-box separating-axis test (SSE). Candidate is complete in logic and close (263 vs 266 B).
- The two masks are globals: abs mask `extern const __m128 g_00000001416CEA60` (as in verified 0x140F16950), sign mask
  `extern const __m128i g_0000000141825850` loaded with `_mm_load_si128` (gives the original's movdqa).
- Remaining diff is register allocation only: the original keeps the sign mask in xmm2 for all three xors (copies each
  vertex, then xorps copy,mask: 4 movaps); ours destroys the mask on the third xor (3 movaps, -3 bytes). In the edge
  part the original holds edgeX in xmm3/edgeY in xmm2, ours the other way round. Tried: xor operand order, min
  nesting/order, separate locals, computing edgeY first. None moved it.
