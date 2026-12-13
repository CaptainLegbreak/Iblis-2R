
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:09:50

# 0x140241190

Reads int cell [nRow + 1][nColumn] of a 9-column grid at tables+0x1500 for data-tables slot nSlot (1..3, asserted);
nColumn > 7 reads column 0. Logic and memory access match; retail hoists the column clamp (cmova into r9d) above the
slot assert, ours computes it after (cmovbe into eax), 3 bytes shorter. Tried ternary both ways and an if into a local.
