
## 2r-9zy1 (claude), 2026-12-20 13:51:50

# 0x1407780B0: per-triangle relaxation of 16-byte positions (SSE)

For each of nTriangles (short at 0xEE): corners a, b, c (shorts, 6-byte records at 0x80), weights x, y, z (12-byte
records at 0x88), positions (__m128 at 0x108); centroid = ((B + A) + C) * g_141824E80 (a third, splatted);
d = (C - centroid) * fScale; A += x*d (A re-read); B = y*d + B; C = z*d + C, the last two stored through a
reloaded pPositions. candidate.cpp has that; 300 vs 315.
Residue: the original saves four GPRs (rbx counter, rdi this, rbp/rsi as i*6 and i*12) and xmm6-8, keeps B in
xmm5, C in xmm6, y and z weights in xmm2/xmm3 loaded before the positions; ours saves three and loads the positions
before the weights. Tried: references, struct copies (worse), scalar locals in the original's load order.
