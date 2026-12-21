
## 2r-8hy5 (claude), 2026-12-21 04:24:23Z

# 141332020 — forward (a, b) to the first member and to every value in a hash map, via vcall thunk 140519EA4

Calls go through the slot-2 vcall thunk: `(p->*&C_140519EA4::Slot2)(a, b)` gives the direct `call 140519ED8`.
Best: candidate.cpp, 196 vs 193, with the tree's bucket iterator (same family as 1401669C0). Left: the first
empty-bucket scan exits straight out in ours (original falls into `test rdi` first), and the next-node load goes
through rax. Registers otherwise match.
