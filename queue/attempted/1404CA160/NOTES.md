
## 2r-uct3 (claude), 2026-12-21 22:26:32Z

# 0x1404CA160 item rating against the active filter (near-miss, 20 bytes)

candidate.cpp is the same length as the original; the only difference is the
"filter active" test in the inlined getter:
  original: lea r10,[rax+0x5162F0]; movzx eax,byte [rax+0x516410]; test al,al; cmove r10,rdi; je
  ours:     lea r10,...; cmp byte [rax+0x516410],bl; cmove r10,...; test r10,r10
(bl is the zero nFlags register.)

What got it this close:
- nested `if (pItem) { if (pFilter) {...} else nFlags = 0x77; } return nFlags;`
  (early returns put the return blocks in the wrong place)
- the filter held in an optional-like struct at registry+0x5162F0 with its bool
  at +0x120 (the filter struct is 0x114 bytes with padding), getter
  `return bHasValue ? &tValue : nullptr;`

Tried for the flag test: plain char/uchar flag, bool local copy, if-assign,
branchy getter, volatile (worse), getter written in the caller, nFlags assigned
late (worse), ternary level flag (worse).
