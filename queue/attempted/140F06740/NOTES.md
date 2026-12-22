
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 05:47:47Z

# 0x140F06740 Iterator_140F05FF0::Next (lane 4, 2r-l4k9)

This is one of a family of 20 functions with the same shape (0x1409B6790, 0x140EFE2B0, 0x140EFE4C0, 0x140EFE6D0, 0x140EFE8E0, 0x140F06320, 0x140F06530, 0x140F06740, 0x140F06950, 0x140F06B60, 0x140F3D760, 0x140F488E0, 0x140F49460, 0x140F5C080, 0x140F7FCE0, 0x140F842F0, 0x140F97520, 0x140F9BD80, 0x140F9E9B0, 0x140FAA500): the Next() of a callback-list iterator. The types come verbatim from the verified 0x140F05FF0, whose unit declares this function.

Logic (best.cpp): clear tCurrent (function first); under the read guard, if the list's version moved, walk the list from the start and take the first callback that Find() does not see in the visited set (the not-found index is the global g_141D38140, read from memory); otherwise take the element at nIndex if it is below the count. Return false if tCurrent equals the empty callback g_142621B58; else push it onto the visited set (grow by n + 8 + n/2 through 0x1407F3920; a failed grow drops it), ++nIndex, return true.

best.cpp is 504 bytes against 513; the logic and order of blocks agree. What differs is register allocation (the game keeps the zero in r12 and saves rbp/r14/r15 in home slots, the list count in r14d, the visited count in edi) and in the store of a found callback: the game stores both fields of tCurrent there and compares tCurrent with the empty callback from memory (object first); ours sinks the object store and compares the function first. Things that mattered: copying the callback field by field with the function first, Find and PushBack as inline helpers, the visited count read inside the loop.
