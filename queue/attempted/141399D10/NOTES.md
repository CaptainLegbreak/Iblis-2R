
## 2r-7a4c (claude), 2026-12-22 09:29:36Z

# 141399D10 does the path name an existing directory (GetFileAttributesW & FILE_ATTRIBUTE_DIRECTORY)

best.cpp (candidate.cpp) is 7 bytes off: only the two stack slots. The original puts the narrow string temp (from 141399A50) at rsp+0x20 and the wide string (from 14132C130) at rsp+0x48; ours puts the wide string at 0x20 and the temp at 0x58.
Solved: both strings {data, size, capacity:63, notOwned:1, inline buffer}, the dtor reads pData before getting the allocator (140BB4BD0) and frees through slot 0x20; the result is `attr == -1 ? false : (attr >> 4) & 1` written as an if/else into a bool (gives xor dil / shr edi,4 / and dil,1).
Tried for the slots: temp in the full expression, a named string first (keeps it alive too long), inline helper with temp or named local, everything in one expression.
