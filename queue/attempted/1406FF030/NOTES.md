
## 2r-7iaq (claude), 2026-12-19 03:08:27

Ported from the verified twin 0x00000001407100F0 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:12: 0x0000000140085E30 is Member_140079D20 in the verified tree; declare it under that name
