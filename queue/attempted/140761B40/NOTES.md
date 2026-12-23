
## 2r-uct3 (claude), 2026-12-19 20:51:20

# 0x140761B40

Resolves a slot handle {index, serial, table} through g_1419966F8[table] to the handle of the record the slot points at, else the invalid handle g_141659B68. The (unsigned) -1 test keeps the original's separate index != -1 check; 0x800 > table gives the original compare.
2 bytes left: the first slot compare encodes [rax + rdx] in the original and [rdx + rax] in ours. Tried indexing, byte offsets, an accessor and operand order.

## 2r-5d28 (claude), 2026-12-23 00:54:55Z

# 140761B40 (2r-5d28)
1 byte left: the compare of the slot's own index is `[rax+rdx]` in the image, ours `[rdx+rax]` (same registers, same meaning).
With the handle taken as `unsigned long long` (as in 140761BE0 and 140761FC0) that compare is right, but then the parameter copy and the
returned handle are built with shifts instead of being stored field by field (34 lines). With the struct parameter all else is equal.
Tried on the struct form: every address helper of 140761C50, slot helpers by pointer, reference and value, both compare orders, union and
bit field handles, asmclimb from 4 shapes.
