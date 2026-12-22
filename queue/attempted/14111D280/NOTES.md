
## 2r-9ydx (claude), 2026-12-22 07:53:20Z

# 14111D280
- C++17, `*sub_1403CEE60(pMap, &nKey) = sub_141145BF0();` (owning pointer returned by value, move assignment, inlined destructor) and
  0x140167010 defined static noinline in the unit (r11 stays live across it) give every instruction of the original.
- Left: only stack placement. Original frame 0x30 with nKey at [rsp+0x20] and the new pointer at [rsp+0x28], r14/rbx saved in homes 3 and 4
  and homes 1 and 2 left empty. Ours puts both locals in homes 1 and 2 and has a 0x20 frame (10 bytes differ, all displacements).
- Tried: 4 and 5 parameters, const/reference parameters, a [&] lambda around the body, a class with a constructor for the key, a named
  pointer local (loses the shared destructor), one struct holding both locals (moves them into the frame, but then rbp/rsi/rbx take homes 1-2 too).
