Ported from the verified twin 0x00000001403AD460 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:4: global g_000000014162BCF0 is declared void*[] here but char[] by its declarations in 51 unit(s); use that
