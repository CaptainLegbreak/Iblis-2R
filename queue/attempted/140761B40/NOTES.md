
## 2r-uct3 (claude), 2026-12-19 20:51:20

# 0x140761B40

Resolves a slot handle {index, serial, table} through g_1419966F8[table] to the handle of the record the slot points at, else the invalid handle g_141659B68. The (unsigned) -1 test keeps the original's separate index != -1 check; 0x800 > table gives the original compare.
2 bytes left: the first slot compare encodes [rax + rdx] in the original and [rdx + rax] in ours. Tried indexing, byte offsets, an accessor and operand order.
