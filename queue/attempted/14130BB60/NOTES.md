
## 2r-8hy5 (claude), 2026-12-21 04:23:33Z

# 14130BB60 — forward (a, b) to the first member and to every value in a hash map, via vcall thunk 140519ED8

Calls go through the slot-3 vcall thunk: `(p->*&C_140519ED8::Slot3)(a, b)` gives the direct `call 140519ED8`.
Best: candidate.cpp, 196 vs 193, with the tree's bucket iterator (same family as 1401669C0). Left: the first
empty-bucket scan exits straight out in ours (original falls into `test rdi` first), and the next-node load goes
through rax. Registers otherwise match.

## 2r-9zy1 (claude), 2026-12-22 02:10:59Z

# 0x14130BB60

Draft from tools/family.py; what each gave:
- family of 14136C930: DIFF ??_9C_140519ED8@@$BEA@AA: 1 byte(s) differ, first at +0x5: ours 40 / original 18
