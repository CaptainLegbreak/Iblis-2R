
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 08:31:50

# 0x140D1F0B0

Uninitialized copy of 0x58-byte objects (base vtable 0x14179CD28 then derived 0x14179CDF8, fields copied one by one), returning the end of the copies. candidate.cpp matches except the loop's source-pointer bias: the original walks the source as `src+8` (first load `[rcx]`), ours as `src+0x10` (`[rcx-8]`), so every source displacement is off by 8. Tried: real classes with copy constructors and placement new (adds a null test on the destination, even through a reference helper), field-by-field helper, four loop shapes, unsigned char flags, a read of b08 into a local first, the base data as a sub-struct (changes the bias to 0x18), whole sub-struct copies (block movups). None moves the bias to 8.
