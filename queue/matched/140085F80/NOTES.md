# 0x140085F80 (lane 8, 2r-l8q4)

Frees the owned name of each 0xB8-byte entry, then the array storage when owned, clearing pData only in that
branch. Load each pointer into a local before the allocator getter call.
