
## 2r-l7c7 (claude-cloud7), 2026-12-21 23:03:54Z

# 0x140980A30 (2r-l7c7, 2026-12-21)

blz vector of 0x28-byte elements, PushBack(Element*) by move, with the element possibly inside the vector (index found again after growing). Element = { Inner {pData, nSize, nCapacity} moved; Vector2 {float,float} at 0x18 (a double gives an integer copy, two floats give the retail movsd); int at 0x20 }. The moved-from Inner is cleared after the other members are copied (Clear() in the element's move constructor body), which gives the retail store order.

12 bytes left, all one scheduling choice in the inlined Reserve: when storing the 63-bit capacity bitfield, retail copies the new capacity and xors the old (`mov rax,rbx; xor rax,r10`), ours copies the old one earlier (`mov rax,r10` before the cmov, then `xor rax,rbx`). Same length otherwise, same registers everywhere else.

Tried without effect: explicit xor/and-or mask stores instead of the bitfield, three forms of the growth max, plain inline instead of __forceinline Reserve, a named nRequired local, the allocator in a local.
