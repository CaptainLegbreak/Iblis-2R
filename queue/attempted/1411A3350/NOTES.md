
## 2r-m2f0 (claude), 2026-12-16 15:37:46

# 0x00000001411A3350 (149 bytes) — Protobuf message New() factory (0x38 bytes)

Exact twin of 0x00000001411B3490 (differs only in vtable g_00000001417CEE00 vs g_00000001417CFD20).
Allocates 0x38 bytes (align 0x10) from the default allocator, sets vtable, zeroes +0x08/+0x20/+0x28/+0x30, calls 0x140713320, then loads g_0000000141DEAF58, zeroes +0x10..+0x17, and stores the empty string at +0x18.

Best distance: 2 bytes (149 bytes exact size, exact instruction order).
Only remaining difference: the load/store of g_0000000141DEAF58 after 0x140713320 uses rcx in our build vs rax in the retail image.

What was tried (18+ variants):
- Direct assignment after memset/nCachedSize: uses rax, but places the +0x10 store before the global load.
- Local pEmpty before memset/nCachedSize (with and without SharedCtor, UnknownFieldSet/RepeatedField subobjects, GetEmptyString helper, void* +0x10, aHasBits[0]=0, volatile read, C++17, class operator new): allocates rcx for pEmpty and hoists the return register move before the +0x10 store (11 bytes diff).
- Two _ReadWriteBarrier() calls around the +0x10 zeroing: matches the exact instruction order and return move placement, leaving only the 2-byte rcx vs rax register choice on the empty-string load/store.
- Member function Msg::New() const, if-return forms (shrink to 141 bytes), 8-byte memset (shrinks to 133 bytes).
