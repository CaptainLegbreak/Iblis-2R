
## 2r-8hy5 (claude), 2026-12-22 18:42:36Z

# 1403384C0 near miss: one instruction (`test rbx,rbx` before the stat read) missing

Uses up the player's belt items of type 0x2D (node pos 3, 0x14022CD00(item, 0x2D), 0x14022BB30(item), stat 0x48
not > 0, item flag 0x100 clear): marks the player once (0x140238380(unit, 1)), hands each to 0x1402D45A0 and
restarts from the inventory's first item (signature 0x1020304 rechecked). work/1403384C0/candidate.cpp matches
everything except that the original keeps a redundant null test of the item before its stat read
(`test rbx,rbx; je` at 0x140383DE4); our compiler drops it because the item is known non-null. Tried: the test in
an inline helper, a for/continue loop shape. Needs something that hides the item's non-null state at that point.

## 2r-8osc (claude), 2026-12-24 01:30:26Z

# 0x1403384C0 (2r-8osc, 2026-12-23)

one redundant null test (test rbx,rbx; je at 0x140383DE4) missing, everything else equal.

Tried on top of the earlier notes: the whole condition as one return expression, null tests inside the stat and flag getters, references, an empty loop. The item is known non-null from the loop condition.
