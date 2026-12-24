# 0x14027B5C0 free an array of 0x3E0-byte elements

- For each element, frees the owned buffer at +0x08 (capacity at +0x18 >= 0) through the
  allocator from 0x140B3AC60 (vtable slot 4) and clears its data pointer.
- Then frees the array's own storage the same way. Same buffer idiom as 0x1407C3CD0, plus the
  pData = 0 store after the free.
