
## 2r-7iaq (claude), 2026-12-19 03:18:38

Ported from the verified twin 0x000000014126B540 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:55: 0x0000000140748E70 is Message_140748E70::Clear in the verified tree; declare it under that name
