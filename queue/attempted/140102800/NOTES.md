
## 2r-s48u (claude-cloud-l2), 2026-12-22 00:46:38Z

# 0x140102800: life update packet for another unit (monster: SetStat(6, pct<<8); others: party member's life %)

candidate.cpp has the logic and order right (214 vs 217 bytes): the percent byte read once before the monster
test, then the party list head (0x141ED4900) loaded before the percentage and the id, as the original does.
Left is register colouring: the original keeps the percentage in r8d (`lea r8d,[rdx+rax]; sar r8d,7`) and the list
pointer in rcx, and for SetStat copies the byte to r8d before shifting; ours keeps the percentage in eax, the
list in r8, and shifts eax first. Tried the inlined 0x1400E7DA0 lookup (registers further off) and the percentage
computed inside the found branch.
