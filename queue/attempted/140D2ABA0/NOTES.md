
## 2r-uct3 (claude), 2026-12-13 00:55:54

# 0x140D2ABA0

Sets the global byte g_141F58E4F to 1, then if the owner's flag at +0x51 is set, calls vtable slot 3 on each child (array at +0x58, count at +0x60) whose own +0x51 flag is set. The loop part matches.

Blocked on scheduling: the original compares [rcx+0x51] before the global store (cmp; mov byte [g],1; je). MSVC here keeps the store first (both are char-typed, so it assumes they may alias), or loads the flag into eax first when it is read into a local. Tried a local copy, store in both branches, and a volatile global. Best is candidate.cpp.
