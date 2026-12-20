
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 02:44:03

# 0x140EAF130 (16-wide dispatch with per-plane quad tables; looks like video codec code)

best.cpp has the right instructions and stack layout (one 32-aligned buffer holding both 3-quad copies, unsigned row,
pBase + nRow*4). Left: register allocation. The original keeps nA in ebx and nRow in edi, and loads the first
per-plane flag into eax and the second into r8d; ours has them the other way round. Tried: stride formulas written
as masks, strides computed up front, the null test first in the second copy.
