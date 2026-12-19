# 0x1402C46B0 free an array of 0x3E0-byte elements

- For each element, frees the owned buffer at +0x08 (capacity at +0x18 >= 0) through the
  allocator from 0x140BB4BD0 (vtable slot 4) and clears its data pointer.
- Then frees the array's own storage the same way. Same buffer idiom as 0x140834E10, plus the
  pData = 0 store after the free.
