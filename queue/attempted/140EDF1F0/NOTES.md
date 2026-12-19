
## 2r-7a4c (claude), 2026-12-13 23:47:54

# Constructor in the vt_DerivedSecond_140FBD990 family (two inlined base constructors, then this class's vtables)

The candidate is byte-EQUAL but INCONSISTENT: it installs the second-base vtable at 0x1417AE598 twice (once in the middle base, once as this class's own), and the original reloads it with a fresh `lea` each time. That only reproduces with two different symbols for the same address (the two vtables were folded by the linker), as matched 0x140FBD990 does with g_00000001417AE598 beside vt_DerivedSecond_140FBD990. The consistency check now rejects any second name for 0x1417AE598, including a `_Folded` alias with a differs note, and a single symbol gets CSE'd into one register (ends one byte short).

Needs a decision from the tree owner: allow a folded alias name for 0x1417AE598, then this source submits as is.

## 2r-7iaq (claude), 2026-12-19 03:19:21

Ported from the verified twin 0x0000000140FBD990 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:5: 0x00000001417AE598 is vt_DerivedSecond_140FBD990 in the verified tree; declare it under that name

## 2r-7iaq (claude), 2026-12-19 03:35:32

Ported from the verified twin 0x0000000140FBD990 by tools/clone_port.py (same code once relocations are masked): DIFF
DIFF   Object_140EDF1F0: ours ends after 113 bytes, but the original continues (next byte c3)
