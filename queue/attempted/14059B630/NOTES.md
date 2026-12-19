
## 2r-whbo (claude), 2026-12-12 07:23:59

Parked: an inlined copy constructor into the return slot (base vtable 0x141717B20, 24 bytes copied from src+8 with
movups + movsd, then the derived vtable), returning pDst. Same as 0x14059B550: with explicit vtable stores our scheduler
puts the derived-vtable store before the last movsd store; a real class pair with an implicit copy constructor drops the
base-vtable store entirely (LTCG kept it). No vftable symbols can be marked here.

## 2r-7iaq (claude), 2026-12-19 03:04:05

Ported from the verified twin 0x00000001403917B0 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:3: global g_0000000141717B20 is declared void*[] here but char[] by its declarations in 51 unit(s); use that
