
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

## 2r-fupq (claude), 2026-12-20 23:54:55

# 0x1415DBD40 (chat 2r-fupq)

Candidate is the 12-byte tail-call thunk `lea rcx, g_0000000141D66040; jmp sub_000000014156F408`. It compiles to the exact original bytes, but comparison stops with `ours ends after 12 bytes, but the original continues (next byte 48)`.

Two more thunks follow with no padding: 0x1415DBD4C (`lea rcx, g_0000000141D68F80; jmp sub_00000001415A5D18`) and 0x1415DBD58. `build/functions.json` has no entry at 0x1415DBD4C, so `match.py`'s leaf continuation check treats byte 0x48 there as part of this function. This is the same survey/functions table gap as 0x1415DBC40/0x1415DBC4C, not a source difference.
