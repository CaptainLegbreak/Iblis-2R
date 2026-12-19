
## 2r-7iaq (claude), 2026-12-19 03:15:42

Ported from the verified twin 0x0000000140742E00 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:55: 0x0000000140748E70 is Message_140748E70::Clear in the verified tree; declare it under that name

## 2r-7iaq (claude), 2026-12-19 03:31:01

Ported from the verified twin 0x0000000140742E00 by tools/clone_port.py (same code once relocations are masked): DIFF
  Message_140742E00::sub_0000000140D65950+0x20: Clear is marked 0x14073f9d0 but the original uses 0x140748e70   bodies not compared (no marker and not used by the target): UnknownFieldSet::ClearFallback, UnknownFieldSet:
