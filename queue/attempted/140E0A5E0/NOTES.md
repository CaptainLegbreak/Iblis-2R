
## 2r-cl07 (claude), 2026-12-22 07:17:57Z

# 0x140E0A5E0 notes (2r-cl07, Dec 22)

Builds a relative-offset layout on the stack (alignment 16, a 0xB00-byte entry table) and adds a 20-byte header plus an array of count (ecx) 64-byte records. It allocates the block with the middleware sub_140E2BC20 and clears the header's +0xC field. It returns the header (null if the allocation failed).

Not attempted: it is the inlined form of the 0x140E16FC0 layout-builder helpers (align, append a 48-byte entry, write the relative pointer), released today because each entry's redundant zero stores after the zeroing could not be reproduced. Here the stack layout has the same entry stores. Solve 0x140E16FC0 first and reuse its Layout/LayoutEntry types.
