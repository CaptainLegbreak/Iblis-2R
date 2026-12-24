
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:20:11Z

# 0x140C56190 (lane 2, 2r-s48u)
List control Select(int row): clamp to [0, rows-1] (rows at +0x878), ask CanSelect (vtable +0x88), and when the
selection (row +0x544, sub-item +0x548) changes, store {row, 0} and, if this control has focus
(g_141E076A8->owner+0x190), call OnSelectionChanged (+0x68) and restart the hover timer (0x1401A0FC0,
0x14060AEF0); then point the related widget (+0x550) back at this control and update the selection group
(0x1405EDCB0 with owner+0x180), recording the related widget at owner+0x198.
Logic matches. Differences: the original copies the row into ebp before the call and writes {row, 0} as one
qword (rbp); ours writes two dwords or, with a Cell struct, goes through a stack temporary. The original has one
shared epilogue (result kept in esi); ours returns early with its own epilogue. Tried two ints, a Cell struct
with == / Is(), building the cell before or after the call.
