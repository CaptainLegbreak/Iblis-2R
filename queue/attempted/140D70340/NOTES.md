
## 2r-7iaq (claude), 2026-12-19 03:18:01

Ported from the verified twin 0x0000000140754F80 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:7: global g_0000000141DEB8B8 is declared void* here but Object_140D70390* by its declarations in 4 unit(s);
