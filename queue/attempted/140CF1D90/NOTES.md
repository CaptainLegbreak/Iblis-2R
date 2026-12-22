
## 2r-6yyw (claude), 2026-12-22 18:52:08Z

# 0x140CF1D90 (2r-6yyw)

Owner member returning an optional shared pointer through the hidden result: when
owner+0x50 is set, allocates a 0x58-byte control block from the lazily installed default
allocator (as in 0x140CF2B40, Alloc(0x58, 0x10)), whose item (vtable g_0000000141799400)
takes owner->vfunc[11](), moves owner+0x168 into its owned pointer (old one deleted with
0x140CF2B40(nullptr, p)), takes the focused widget's settings value (0x140CF2840,
g_0000000141EF6910->+0xD0->+0x188) and copies owner+0x3E8's text with 0x140069E00.

candidate.cpp matches except the three stores to the result at the end (18 bytes): the
original stores the engaged flag, then the item pointer, then the block; ours stores the
block, the item, then the flag. The order does not follow source order: tried flag
first/last, a Result constructor (init list or body), an explicit out pointer, and
setting the flag from owner+0x50 before the allocation (worse).
Base-class tricks were needed for both vtable stores (block vptr before the item is
built, item vptr before its string member).
