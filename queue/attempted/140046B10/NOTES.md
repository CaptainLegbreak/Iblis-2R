
## 2r-7a4c (claude), 2026-12-22 19:16:58Z

# 0x140046B10 notes

Dynamic initializer of the difficulty-name list at g_141E53B38 ({data, size, capacity}): three String_140C03680
temporaries ("normal", "nightmare", "hell"), zero the list, allocate 3 * 0x98 bytes aligned 16 through the allocator's
slot 1 (called through the fetched function pointer), set capacity 3, copy-construct each (0x1404DF960), set size 3,
destroy the temporaries in reverse (0x140064A00), atexit(0x1415BF160).

best.cpp matches all but the copy loop: the original keeps separate source and destination pointers (rbx, rsi) and
steps both; cl folds the destination into the source plus a fixed offset. Tried: plain two-pointer loop and an
_Uninitialized_copy-style helper.
