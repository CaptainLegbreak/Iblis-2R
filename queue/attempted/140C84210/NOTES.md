
## 2r-7iaq (claude), 2026-12-19 03:14:46

Ported from the verified twin 0x00000001407C68F0 by tools/clone_port.py (same code once relocations are masked): DIFF
  with the PGO layout (folded _tls_index to 0 at +0xf; moved the static guard's initialiser inline at +0x27 (68 bytes)): sub_0000000140C84210+0x42: Object_00000001407C68F0::Object_00000001407C68F0 is marked 0x140069180 b
