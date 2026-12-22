
## 2r-7a4c (claude), 2026-12-22 03:25:54Z

# 14088CB40: EmplaceBack on a Blizzard array of 8-byte entries {uchar, uchar, int}; it grows by half
# (at least by one) through the 0x140BB4BD0 allocator with align 4, then frees the old storage
# when the array owned it

candidate.cpp: the same size as the original, with 13 bytes different, all in the emplace tail. The
grow path matches. `#include <new>` placement new (no null check) on `pData + nCount` gives the
original's count-then-data loads.

What's left: the original loads the second char (`movzx edx,[r14]`), forms the slot address, then
loads the first char (`movzx ecx,[r15]`). Ours forms the address first, then loads both in order.

Tried:
- A member Set(uchar, uchar, const int&) on `pData[nCount]` got the load order right, but loads data
  before count (321 bytes).
- Ctor by value/by reference, body assignment, and an aggregate temp copy: none of them changed it.
