# 0x1400CCAD0

Shrink-to-fit of an allocator-backed byte array {allocator, data, size, capacity}: frees it when empty, otherwise reallocates to max(size, 8) when that is below the capacity, copies, frees the old buffer.

The copy length has to be read into a 64-bit local first (mov r8d,[size]; test r8,r8); testing the 32-bit field gives test eax,eax.
