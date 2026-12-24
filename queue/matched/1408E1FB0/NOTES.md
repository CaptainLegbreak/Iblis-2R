# 0x1408E1FB0

Scalar deleting destructor: the member at +0xC0 (0x14089C0D0 when set), then the owned buffer at +0x08 (freed through 0x140B3AC60 unless the capacity's top bit marks it not owned), then the lazy default allocator frees the object when bit 0 of the flags is set. Built from the verified 0x14025E400. Call each member's destructor explicitly: `pThis->~Object()` passes pThis as `this`, so MSVC drops the `test rdi, rdi` before the free.
