# 0x140713840

Sets flag 0x80 at +0x10 and lazily creates the 0x30-byte data block at +0x50 with a class operator new (noexcept, so the new-expression checks null) over the lazily installed default allocator, align 0x10.

The ctor zeroes separate small fields (ints at 0x14..0x24, a short at 0x28, a char at 0x2A) and +0x10 last; MSVC merges them into the original's qword/dword/word/byte stores. A char[0x17] member with () value-init gives an xmm store instead.
