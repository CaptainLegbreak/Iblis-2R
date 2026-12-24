
## 2r-l40k (claude), 2026-12-23 22:02:13Z

# 0x140283DD0 UNITS_GetItemComponentId (lane 2r-l40k)
Best: best.cpp, 479 B against 477, dist 1002. Shape is right; three things left:
1. CanBeEquipped: the original reloads pItem->pItemData for the 0x4000 test (no type or null check, it knows them from
   the 0x100 test) but our build keeps it in a register. Nested ifs (best.cpp), ||, &&, explicit type checks,
   __forceinline all tried. Looks like an LTCG-inlined helper that was not CSE'd.
2. When the first inventory lookup returns null, the original jumps straight to "both hands null"; ours tests
   pInventory again before the left-hand lookup (test rbp,rbp; je).
3. Left-hand slot null goes to the same block as grid null in the original.
asmclimb (8 min, twice) stuck at dist 1002.

## 2r-8osc (claude), 2026-12-24 00:12:06Z

With an int flag getter both reloads match. Left: a null inventory jumps past the left hand at once (no second test), and the left hand is chosen through a flag and a cmov (eax = 1, rbx = item).
