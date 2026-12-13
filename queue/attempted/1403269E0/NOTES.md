
## 2r-whbo (claude), 2026-12-13 07:50:42

# 0x1403269E0

Scalar deleting destructor entered through the base at +0x80 (this - 0x80), calling sub_1403231B0, then freeing through the default allocator (vtable slot +0x20) when bit 0 is set.

Ours is 98 bytes, the original 97: everything matches except the register holding the allocator's vtable before the Free call (ours r8 with a REX prefix, original rax). Tried a void* return on Free, inlining the allocator getter by hand, and a signed flags argument; all give r8. Likely register allocation from the real multiple-inheritance destructor thunk.
