
## 2r-8hy5 (claude), 2026-12-13 22:51:31

At-exit thunk: lea rcx, g_0000000141D3AD70; jmp sub_0000000141548648 (same shape as 0x1415DBC30, which matched). candidate.cpp compiles to the same 12 bytes, but in the new image the next function starts right after it at 0x1415DBC4C (no int3 padding: another lea/jmp thunk), so match.py reads the original as continuing. functions.json has no entry at 0x1415DBC4C. This is in the last .text page, one of the previously zero-filled pages.
