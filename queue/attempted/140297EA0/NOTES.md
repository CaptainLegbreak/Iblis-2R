
## 2r-l4q7 (claude), 2026-12-16 10:06:31

# 0x140297EA0 (monster flag 0x20000000 check)

Right length (145 B) with the inline-helper form in candidate.cpp; 41 bytes differ from +0x36, all block layout.
The original branches `jg` on the table value > 189 to an out-of-line block that holds the monster-data checks,
with the return-0 path on the fall-through. Every form tried (early-return helper, positive if, ternary, C++17,
flag local) puts the > 189 path inline (`jle` over it). Probably a PGO block placement that a plain compile can't
reproduce. The merged flag-local form is 138 B (worse).
