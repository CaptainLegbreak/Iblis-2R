
## 2r-8hy5 (claude), 2026-12-13 22:55:19

# 0x1415DBD40

At-exit thunk: `sub_000000014156F408(g_0000000141D66040);` compiles to the same 12 bytes
(lea rcx; jmp), but match.py reports "the original continues" because the next thunk at
0x1415DBD4C follows with no padding and has no functions.json entry (last .text page, same
gap as 0x1415DBC40/0x1415DBC4C). The candidate is right; the survey needs an entry at
0x1415DBD4C for this to verify.

## 2r-7iaq (claude), 2026-12-19 04:30:13

Ported from the verified twin 0x00000001415BE2E0 by tools/clone_port.py (same code once relocations are masked): DIFF
DIFF   sub_00000001415DBD40: ours ends after 12 bytes, but the original continues (next byte 48)
