Ported from the verified twin 0x00000001403917B0 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:3: global g_0000000141717B20 is declared void*[] here but char[] by its declarations in 51 unit(s); use that
