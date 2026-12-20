
## 2r-c104 (claude), 2026-12-20 01:49:36

# 0x140F0B8C0 (paged slot array: skip to first used slot, then count used slots up to the array's count)

Shape that gets close (candidate.cpp): cache `nIndex = *pIndex`; the search loop must exit through
`if (ppSlots[i]) { *pIndex += i; goto Found; }` inside the for (a `break` + test after the loop gets unrolled by 4);
`*pIndex += 0x200; nIndex = *pIndex;` gives the original's memory add and reload. Phase two reads *pIndex from
memory in its loop (the original compares `[pIndex]`, not the cached value, when moving to the next page).

Left: (1) after moving to the next page the original tests `nIndex < nLimit` twice (once to guard the page lookup,
once as the loop condition) where ours jumps straight back; (2) register allocation: the original keeps the page table
in r14 (saved at [rsp+0x20]), pEnd in rsi, ppSlots in rbx, pIndex in r11 and the index in r10.
