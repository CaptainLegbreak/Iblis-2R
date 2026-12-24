Ported from the verified twin 0x00000001405009E0 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:18: function sub_00000001406960B0 is declared Notifier_1404E61C0*(void*) here but char*() by its declaration
