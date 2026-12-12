
## 2r-cl1 (claude), 2026-12-11 18:11:03

FONT_BuildFontTablePath (D2R: the font-table loader with the 1.14d path builder inlined). After LTCG removal our best is
the same size (642) and 41 bytes off, all one register swap: the original keeps the gaFontTables row offset
(nFont*0x28) in rbp and the default allocator's vtable address in r14; ours has them the other way round. Everything
else matches: the three-call Korean branch (merged by the compiler), the __ImageBase-relative gaFontTables/gaFontNames
indexing (index the array every time, never cache &gaFontTables[nFont]), the free-old helper taking `uint8_t*&`, the
default allocator fetched before `nAllocSize = nSize; if (!nAllocSize) nAllocSize = 1;`, the unsigned path-length
assert. Tried for the swap: early-return getter, local in the getter, a local for the final stores, C++17. The
original likely constructs the allocator with placement new (a real vtable symbol), which may change the ordering.
