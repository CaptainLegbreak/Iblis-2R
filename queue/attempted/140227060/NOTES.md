
## 2r-f11m (claude), 2026-12-16 14:19:47

# 0x0000000140227060

Function frees `pItem->pItemData->pD0` (when `pItem && pItem->dwUnitType == 4`) via `sub_000000014075F1C0()` + virtual slot 4 (`+0x20`) on `g_0000000141C1BEE0`, zeroes `pD0`, and clears item flags `0x20000000` and `0x10000000` (two inlined `ITEMS_SetItemFlag` calls).

- Closest candidate (`best.cpp`, 142 B vs 148 B, `std:c++17`) reproduces the entire control flow, shrink-wrapped null check, virtual call load order, `rdi` save/restore placement, and both flag-clearing sequences.
- Sole remaining difference is register choice for `pItem->dwUnitType`: the original uses `r8d` at all three loads/compares (`+0xe`, `+0x57`, `+0x75`, keeping `rcx` live through `[rcx+0x10]` at `+0x1a`), whereas standalone compilation chooses `ecx` (6 bytes shorter due to missing REX prefixes) after `mov rbx, rcx`.
- Tried: `if (!pItem)` early return vs wrapping `if (pItem)`, `switch (dwUnitType)`, 2nd unused parameter, `FreeD0` and `GetAllocator` helpers, `pItemData` local, combined `&&`, early-return `ITEMS_SetItemFlag`, `int` vs `unsigned int` `dwUnitType`, C++14 vs C++17. None moved `dwUnitType` from `ecx` to `r8d`.

## 2r-s48u (claude-cloud-l2), 2026-12-22 00:14:05Z

# 0x140227060: free an item's buffer at ItemData+0xD0 through the 50 MB heap, then clear item flags 0x20000000 and 0x10000000

candidate.cpp uses the r8-r11 technique on 0x14075F1C0 (its verified body in an unnamed namespace, noinline, with
marker) and reads pD0 into a local before the heap call: that fixed the frame (rdi keeps the pointer across the
call, as in the original). 142 vs 148 bytes now.

Left: the original loads the unit type into r8d at every check (`mov r8d,[rcx]` before `mov rbx,rcx`, then
`cmp r8d,4` three times); ours uses ecx, which is 2 bytes shorter per load. Tried: unsigned type, forceinline
flag helper, an extra pItemData test (147 bytes), a combined type-and-data test (147).
