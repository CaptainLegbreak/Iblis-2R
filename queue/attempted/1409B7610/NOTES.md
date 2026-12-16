
## 2r-m2f8 (claude), 2026-12-16 15:34:59

# 0x00000001409B7610

Exact 149 B structural match; only the volatile register assignment in the inline linear-search loop differs.

- Calls `sub_00000001409B3B70(pThis, pArg1, pArg2)` then virtual slot `0x38` on `pThis` with `(pArg1, pArg2)`.
- Searches `pArg1->pTable` (+0x20: `pEntries` at +0x30 of stride `0x28`, `nCount` at +0x38) for `g_0000000141E53498` (`nKey` at entry +0x00), sets `pThis->bFlag94` (+0x94) to `(pEntry && pEntry->bFlag != 0)` (`bFlag` at entry +0x04), and tail-calls virtual slot `0x20` on `pThis`.
- Remaining diff (register allocation only, exact same 149-byte size and instruction sequence):
  - Original allocates `{eax=nKey, edx=i, r8=i*5, r9d=nCount, r10=pTable/pEntries}` (so `mov eax, [g_141E53498]` is 6 bytes, landing at +0x32).
  - Ours allocates `{r10d=nKey, eax=i, rdx=i*5, r8d=nCount, r9=pTable/pEntries}` (shifted by one slot in MSVC's volatile register preference list because `i` beats `nKey`, making `mov r10d, [g_141E53498]` 7 bytes).
- Tried: `Table::Find` method vs free `FindEntry` (both arg orders) vs inline loop, `const unsigned int&` / `const int&` with local copy `nVal` (needed to hoist the global load before the empty-count test), wrapper `Key` struct by value, `volatile` global, signed vs unsigned key, reversed comparison order (gives `39` instead of original `3B`), `do`/`while` loop, C++14 vs C++17, and `if`/`else` for `bFlag94`.
