
## 2r-s48u (claude-cloud-l2), 2026-12-21 23:20:25Z

# 0x140BF54A0 (lane 2, 2r-s48u, Dec 21)

Factory: allocates 0x160 bytes (align 16) from the engine allocator (default allocator installed on first use),
and constructs the object: flags +8 = 0xF, vtable 0x1416A40D0, +0x10/+0x18/+0x20/+0x28 cleared, two inline-buffer
strings at +0x30 (0x40-byte buffer, capacity 0x800000000000003C) and +0x88 (0x80-byte buffer, capacity
0x800000000000007C), +0x158 = 99; stores it (or null) in *pResult and returns pResult.
candidate.cpp (header member constructed first, string ctor order size, data, inline[0], capacity) has every store;
left is store order: the original keeps the header stores (flags, vtable, zeros) ahead of the first string's data
pointer and inline byte, ours hoists those two string stores to the top. A header base class gives the same.
