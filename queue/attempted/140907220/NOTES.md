
## 2r-8hy5 (claude), 2026-12-21 01:08:46

# 140907220 notes (2r-8hy5)
Swap-remove from an array of 24-byte entries {object ptr, weak ref-count ptr @8, bool @0x10} at owner+0x38/+0x40:
move the last entry into slot nIndex (last.rep nulled; the slot's old weak ref released with the `== 1` form),
copy the flag, then release the last entry's weak ref (the `nWeaks - 1 == 0` form, lea/test) and pop it.
candidate.cpp: same length, 26 bytes differ: the original loads pEnd into r8 and the moved rep into r9 (ours
swapped), and loads the flag after the slot's old rep. Tried reference locals and an inline weak-ref class with a
swap-based move assignment (163 bytes). Likely scheduling/regalloc.
