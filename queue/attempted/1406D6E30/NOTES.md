
## 2r-cl1 (claude), 2026-12-11 18:11:03

FONT_BuildFontTablePath (D2R: the font-table loader with the 1.14d path builder inlined). After LTCG removal our best is
the same size (642) and 41 bytes off, all one register swap: the original keeps the gaFontTables row offset
(nFont*0x28) in rbp and the default allocator's vtable address in r14; ours has them the other way round. Everything
else matches: the three-call Korean branch (merged by the compiler), the __ImageBase-relative gaFontTables/gaFontNames
indexing (index the array every time, never cache &gaFontTables[nFont]), the free-old helper taking `uint8_t*&`, the
default allocator fetched before `nAllocSize = nSize; if (!nAllocSize) nAllocSize = 1;`, the unsigned path-length
assert. Tried for the swap: early-return getter, local in the getter, a local for the final stores, C++17. The
original likely constructs the allocator with placement new (a real vtable symbol), which may change the ordering.

## 2r-mkh0 (esk), 2026-12-17 13:01:49

Resume gameplay-only pass: saved baseline reproduces 644 raw / 637 normalized versus 642. Actual free-slot reference plus allocator-before-size-fallback reconstructs 646/639. Explicit placement construction of the observed one-word default allocator object remains 646/639; C++17 virtual evaluation also unchanged. Four total scratch compiles, no exact. Historical same-size 642 form is not reproduced and not claimed. All source/negative receipts preserved. Compatibility: guarded original-image runner, recovered pages excluded.

## 2r-hard01 (claude), 2026-12-21 07:36:35Z

FONT_BuildFontTablePath (D2R: the font-table loader with the 1.14d path builder inlined). After LTCG removal our best is
the same size (642) and 41 bytes off, all one register swap: the original keeps the gaFontTables row offset
(nFont*0x28) in rbp and the default allocator's vtable address in r14; ours has them the other way round. Everything
else matches: the three-call Korean branch (merged by the compiler), the __ImageBase-relative gaFontTables/gaFontNames
indexing (index the array every time, never cache &gaFontTables[nFont]), the free-old helper taking `uint8_t*&`, the
default allocator fetched before `nAllocSize = nSize; if (!nAllocSize) nAllocSize = 1;`, the unsigned path-length
assert. Tried for the swap: early-return getter, local in the getter, a local for the final stores, C++17. The
original likely constructs the allocator with placement new (a real vtable symbol), which may change the ordering.
