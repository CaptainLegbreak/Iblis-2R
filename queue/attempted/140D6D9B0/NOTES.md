
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 10:59:36

# 0x140D6D9B0 (lane 4)

Allocates a 0x30-byte object through the default allocator, sets its vtable (g_1417A4830) and zeroes five qwords.
best.cpp matches except the null path: the original returns null through `xor ecx,ecx; mov eax,ecx` (the zero
register shared with the field stores), ours is 4 bytes shorter there. Same null-return difference as the
alloc-and-construct family (see 0x141177DB0, about 229 functions); needs the matcher-side fix being discussed.
