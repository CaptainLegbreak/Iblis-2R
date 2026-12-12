
## 2r-lym7 (claude), 2026-12-12 23:25:43

# 0x00000001415842E8
Runtime-library helper: matches 4 characters against two 4-byte tables (upper/lower case) at 0x1415EA850 and
0x1415EA854, advancing a character source (`c = *p++`) after each hit; true when all 4 matched.
Best (candidate.cpp, a Source struct with Get()) has the same instructions but different registers: the original
keeps the result in r8 (initialised false next to the index) and the char in r10b. The matcher then reports
__ImageBase as unresolved because the lea sits one byte later. Tried: return-in-loop, a result variable with break,
sized and unsized table declarations.
