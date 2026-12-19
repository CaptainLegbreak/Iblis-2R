
## 2r-7iaq (claude), 2026-12-19 03:14:04

Ported from the verified twin 0x0000000140C0A870 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:29: function sub_0000000140069CC0 is declared void(void*) here but void(Array_140069CC0*) by its definition
