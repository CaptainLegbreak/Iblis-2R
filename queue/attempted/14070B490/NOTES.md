
## 2r-7iaq (claude), 2026-12-19 03:09:23

Ported from the verified twin 0x00000001400AD110 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:10: function sub_00000001400AD4E0 is declared void(Array_00000001400AD110*,unsigned long long) here but void
