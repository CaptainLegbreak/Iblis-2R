
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:00:19

# 0x1401CBE30 notes (lane 4)

best.cpp matches except the order of two instructions in the loop (6 bytes): the original loads the id, moves the
unit into rcx and then adds the counter; ours adds before moving rcx, because our call still sets the LTCG-dropped
second argument of sub_1400E28D0 (`xor edx, edx` between the load and the add; the matcher removes the instruction
but not its effect on scheduling). Tried: i + id, a named id local, passing i as the dropped argument, an inline
two-argument wrapper. The version read needs `if (!pUnit) return 0; return pUnit->tableIndex;` in a helper
(the ternary flips the branch). nIndex is passed through untouched in rdx to sub_1401B75D0.
