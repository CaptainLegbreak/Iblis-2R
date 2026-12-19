
## 2r-38pl (claude-cloud), 2026-12-13 07:59:50

Twin of 0x00000001405A0740 (same instruction shape) re-addressed: DIFF. sub_00000001408B66E0: 2 byte(s) differ, first at +0x2b: ours b0 06 00 00 48 3b de 75 / original 50 02 00 00 48 3b de 75 numbers that differ: 0x6b0->0x250

## 2r-7iaq (claude), 2026-12-19 03:11:43

Ported from the verified twin 0x00000001401AF670 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:14: function sub_00000001408B7390 is declared void(Element_1401AF670*) here but void(Object_1408B7390*) by i
