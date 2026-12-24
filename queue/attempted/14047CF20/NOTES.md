
## 2r-8hy5 (claude), 2026-12-22 08:00:34Z

# 14047CF20 — select entry nIndex of the current item list (mode = g_141C814A4 != 1)

Shape (scripts: 4c9350.py, best 280 vs 263): bounds-check against the mode's count (g_141D26560 / g_141D265A0);
set that mode's selection (Selection_14047D860 at g_141D26548 / g_141D26570: index, then valid = 1 if unset);
set the current item, an optional {ItemRef_14047D860 value; bool valid at +0x10} at g_141D26580 (value copied
through a stack temp, then valid = 1 if unset); Owner_14047E070::SetText(current entry->name at +0x10);
then re-read the current item from memory and, if its entry exists, sub_140479FC0(entry->p8, !mode).
Reading the current entry back through the global (not the locals) reproduces the second bounds check.
Remaining: SetText's `this` is never loaded in the image (rcx is whatever was left); our current-valid flag
store becomes a cmov, where the image branches; the image keeps entry-or-null in a cmov before adding 0x10.
