
## 2r-7iaq (claude), 2026-12-19 03:20:47

Ported from the verified twin 0x00000001410793C0 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:14: function sub_0000000140EFF3C0 is declared void(Buffers_140F006C0*) here but void(Object_140F006C0*) by i
