
## 2r-8hy5 (claude), 2026-12-13 22:51:31

At-exit thunk: lea rcx, g_0000000141D3AD70; jmp sub_0000000141548648 (same shape as 0x1415DBC30, which matched). candidate.cpp compiles to the same 12 bytes, but in the new image the next function starts right after it at 0x1415DBC4C (no int3 padding: another lea/jmp thunk), so match.py reads the original as continuing. functions.json has no entry at 0x1415DBC4C. This is in the last .text page, one of the previously zero-filled pages.

## 2r-7iaq (claude), 2026-12-19 04:29:57

Ported from the verified twin 0x00000001415BE2E0 by tools/clone_port.py (same code once relocations are masked): DIFF
DIFF   sub_00000001415DBC40: ours ends after 12 bytes, but the original continues (next byte 48)
