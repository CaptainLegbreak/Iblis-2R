
## 2r-7iaq (claude), 2026-12-19 03:05:06

Ported from the verified twin 0x00000001405C6240 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:7: 0x0000000140591720 is Payload_140847CA0 in the verified tree; declare it under that name
