
## 2r-7a4c (claude), 2026-12-12 07:01:06

# 0x140A68430

Keeps its first argument in r10 across the call (LTCG knew the callee leaves r10 alone); a standalone unit saves it
in a callee-saved register instead. Same family as 0x140A67800 and MATCHING_LESSONS "A value kept in r10/r11 across
a call".
