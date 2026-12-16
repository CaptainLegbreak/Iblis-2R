
## 2r-m2f0 (claude), 2026-12-16 15:38:02

# 0x00000001411B3490 (149 bytes) — Protobuf message New() factory (0x38 bytes)

Exact twin of 0x00000001411A3350 (differs only in vtable g_00000001417CFD20, matching copy ctor 0x1411B3370).
Allocates 0x38 bytes (align 0x10) from the default allocator, sets vtable, zeroes +0x08/+0x20/+0x28/+0x30, calls 0x140713320, then loads g_0000000141DEAF58, zeroes +0x10..+0x17, and stores the empty string at +0x18.

Best distance: 2 bytes (149 bytes exact size, exact instruction order).
Only remaining difference: the load/store of g_0000000141DEAF58 after 0x140713320 uses rcx in our build vs rax in the retail image.

Tested the full matrix on its identical twin 0x00000001411A3350 (18+ variants: direct assignment, local pEmpty, SharedCtor, subobject ctors, GetEmptyString helper, class operator new, C++17, volatile read, member New() const, _ReadWriteBarrier). With two _ReadWriteBarrier() calls around the +0x10 zeroing, both twins match instruction order exactly and differ only in rcx vs rax on the empty-string pointer.
