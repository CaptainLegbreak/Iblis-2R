
## 2r-7a4c (claude), 2026-12-21 04:00:27Z

# 14094E1B0: fill a selection of item indices

Logic in candidate.cpp (370 B against 385): take-all = owner flag bit 0 (+0x24) or the bAll argument; type 0xC00, or
0x4C00 for mode (+0x40) 1 or 2 (switch with an explicit case 0); when the selection is enabled (+0x4A) store the type
and a 12-byte info {owner+0x10 qword, +0x18 dword} built as a temporary (ctor) and copied with movups; reserve the
pick array (0x1407E61B0) up front; for each item (stride 0x50, selected byte +0x48) append {1, index} with the
grow-by-half-plus-8 resize, failing on g_141D38140 for the new index; mark partial (type |= 1).
Left: register allocation. The original keeps take-all in bl and spills it to the pOwner home slot, reloading it after
each append; pSource is re-read from its home slot after the reserve call; r15 holds the selection, r14 the item
offset. Ours puts take-all in r13b and the selection in rdi.
