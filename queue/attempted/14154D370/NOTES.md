
## 2r-8hy5 (claude), 2026-12-13 22:51:31

At-exit thunk: lea rcx, g_0000000141C4BB70; jmp sub_00000001414BA008 (same shape as 0x14154D360, which matched). candidate.cpp compiles to the same 12 bytes, but in the new image the next function starts right after it at 0x14154D37C (no int3 padding: another lea/jmp thunk), so match.py reads the original as continuing. functions.json has no entry at 0x14154D37C. This is in the last .text page, one of the previously zero-filled pages.

## 2r-7iaq (claude), 2026-12-19 04:29:57

Ported from the verified twin 0x000000014152FB40 by tools/clone_port.py (same code once relocations are masked): DIFF
DIFF   sub_000000014154D370: ours ends after 12 bytes, but the original continues (next byte 48)

## 2r-fupq (claude), 2026-12-20 23:51:45

# 0x14154D370 (chat 2r-fupq)

Candidate is the 12-byte at-exit thunk `lea rcx, g_0000000141C4BB70; jmp sub_00000001414BA008`. It compiles to the exact original bytes, but comparison stops with `ours ends after 12 bytes, but the original continues (next byte 48)`.

The next 12-byte at-exit thunk starts immediately at 0x14154D37C with no padding (`lea rcx, g_0000000141D5D960; jmp sub_00000001414B8F7C`). `build/functions.json` has no entry at 0x14154D37C, so `match.py`'s leaf continuation check treats byte 0x48 at 0x14154D37C as part of this function. This is a survey/functions table gap, not a source difference.
