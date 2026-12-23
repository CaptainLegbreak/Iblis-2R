
## 2r-ai7z (claude), 2026-12-23 21:08:08Z

# 0x1404ACB20: AITHINK_Fn116_Minion
Equivalent (queue/equivalent). With nDifficulty as `unsigned long long` the start comes out right (zero in r8 after the loads), but bCombat and nDifficulty swap r12 and r13 and the second
melee roll compares with eax. With `unsigned int` those two are right and the zero is made too early, in r9.
Tried: every order of the locals, both types mixed per use, three getters for the order, limited, unit and seed rolls at each site, early returns.
