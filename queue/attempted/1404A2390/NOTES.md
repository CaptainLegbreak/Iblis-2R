
## 2r-ai7z (claude), 2026-12-23 21:08:08Z

# 0x1404A2390: AITHINK_Fn050_Mephisto
The logic is the 1.14d body, with 1.14d's skill in the walk-away state gone; candidate.cpp holds all of it (2,309 of 2,318 bytes, 247 lines apart, most of it block order).
0x1404A30D0 is the same function with a search for allies in front: UberMephisto, not Diablo.
Left:
- Block order: the original puts the burst (state 2) right behind the code that chooses it, then the switch, the default state, states 3 and 1. Ours starts with the switch.
  All 120 orders of the cases give the same layout, and so do the loop with goto of 1.14d and a plain else.
- The zero of `nInjury` is `mov ecx,0; mov r11d,ecx; cmovns r11d,edx`, and the constants 4 and 32h come from it in r12 and r9.
- `% 3 + 3` needs `(int)(roll % 3) + 3` for `lea eax,[rcx+3]`.
