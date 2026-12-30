
## 2r-l41k (claude), 2026-12-30 10:12:25Z

# 0x1402EADA0

Picks the monsters of a level region at random (D2MOO's region set-up). This source has every step right; what's left: the original loads the nightmare list's
count twice (edi and r8), keeps the data table's address in r11 over the loops, and has the seed, the count and the pick count in rsi, edi and r13.
What helped: a SEED setter that takes low and high by value (stores high, then low, with the low one late), `nLeft` set in both branches.
`int nLeft = nNormal; if (bNightmare) nLeft = nNightmare;`, then `Min`, then the copy in an `if (bNightmare)` of its own gives the two loads and the r11, but then the compiler
keeps nLeft - 1 in a register of its own (ebp) through the loop, which costs the frame 8 bytes. A form with both would be the match.
