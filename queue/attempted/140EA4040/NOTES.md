
## 2r-s48u (claude-cloud-l2), 2026-12-21 23:07:39Z

# 0x140EA4040 (lane 2, 2r-s48u, Dec 21)

Quad index-list writer (v, v+1, v+2, v+2, v+3, v per quad, base nBase, nQuads quads into pIndices; first param
unused). Aligned buffers: SSE2 intrinsics with _mm_stream_ps two quads per step (offset vectors {0,1,2,2},
{3,0,4,5}, {6,6,7,4} at 0x1415E7030/0x1415E7070/0x1416CEFB0, step {8,8,8,8} at 0x141823770), a half-step tail with
two _mm_store_ss, then _mm_sfence. Unaligned: scalar loop. candidate.cpp has the logic and both loops right.

Left: the original loads the step first, broadcasts nBase into one register, copies it twice and adds each offset
vector as a memory operand (`paddd xmm3, [c0]`); ours loads all three offset vectors into registers and adds the
broadcast base. Tried: add operand order, static const int[4] arrays, an explicit pshufd broadcast. The original's
constants may be named globals rather than literals (their .rdata spacing is irregular).
