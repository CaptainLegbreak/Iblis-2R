
## 2r-7a4c (claude), 2026-12-13 07:28:28

# Notes

Pool slot free: bounds and used-count checks, then the slot's next-free link, two marker values, -1,
null object, used count down and the free head set. Everything matches except the first store's
address form: the original encodes [r8 + rcx + 0x28] (scaled offset as base), ours [rcx + r8 + 0x28].
Tried indexing, byte-offset arithmetic in both orders, pointer-plus-index and a free-head local.
