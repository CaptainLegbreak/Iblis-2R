
## 2r-f11m (claude), 2026-12-16 14:19:47

# 0x000000014026DFA0

Function frees `pItem->pItemData->pD0` (when `pItem && pItem->dwUnitType == 4`) via `sub_00000001407D0100()` + virtual slot 4 (`+0x20`) on `g_0000000141D0B100`, zeroes `pD0`, and clears item flags `0x20000000` and `0x10000000` (two inlined `ITEMS_SetItemFlag` calls).

- Closest candidate (`best.cpp`, 142 B vs 148 B, `std:c++17`) reproduces the entire control flow, shrink-wrapped null check, virtual call load order, `rdi` save/restore placement, and both flag-clearing sequences.
- Sole remaining difference is register choice for `pItem->dwUnitType`: the original uses `r8d` at all three loads/compares (`+0xe`, `+0x57`, `+0x75`, keeping `rcx` live through `[rcx+0x10]` at `+0x1a`), whereas standalone compilation chooses `ecx` (6 bytes shorter due to missing REX prefixes) after `mov rbx, rcx`.
- Tried: `if (!pItem)` early return vs wrapping `if (pItem)`, `switch (dwUnitType)`, 2nd unused parameter, `FreeD0` and `GetAllocator` helpers, `pItemData` local, combined `&&`, early-return `ITEMS_SetItemFlag`, `int` vs `unsigned int` `dwUnitType`, C++14 vs C++17. None moved `dwUnitType` from `ecx` to `r8d`.
