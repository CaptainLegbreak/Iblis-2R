
## 2r-8hy5 (claude), 2026-12-13 22:55:19

# 0x1415DBD40

At-exit thunk: `sub_000000014156F408(g_0000000141D66040);` compiles to the same 12 bytes
(lea rcx; jmp), but match.py reports "the original continues" because the next thunk at
0x1415DBD4C follows with no padding and has no functions.json entry (last .text page, same
gap as 0x1415DBC40/0x1415DBC4C). The candidate is right; the survey needs an entry at
0x1415DBD4C for this to verify.
