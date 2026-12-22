
## 2r-c104 (claude), 2026-12-22 21:03:26Z

The same function as 0x1408FC970 for 20-byte items (unsigned key, 16-byte value), whose value is the constant at 0x14165C000 copied to a local.
Gap opener: 0x1408FD720 (verified). Start from 0x1408FC970's kept source and notes.
- The original has a stack cookie. Neither an int[4], char[16], float[4] member copied whole, by memcpy or with _mm_loadu/_mm_storeu, nor a plain
  aggregate item gives one here; only an element-by-element copy loop does, and that loop is not turned into the original's movups.
- Frame: value +0x20, gap +0x30, item +0x48 (not shared with the gap), cookie +0x60. The allocator is called as `call [rax+8]` (no local pointer).
