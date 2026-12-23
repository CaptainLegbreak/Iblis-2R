
## 2r-ai7z (claude), 2026-12-23 22:00:06Z

# 0x14049E820: AITHINK_Fn030_Fetish
Whole AI, 1.14d's body; left are two spots.
1. In state 0 the original has its own copy of "roll under aip1: strike, else idle"; the strike is shared with state 1, the roll isn't. Written the same way in both states, ours merges the
   roll too. A `SEED_RollLimitedRandomNumber` in state 0 (this candidate) keeps them apart but computes in r9, not rcx.
2. Where the shaman's order is followed: `mov [rax+20h],0Dh` comes before `mov rcx,rbp` in the original.
Needed: both order types (1 and 10) in one condition with the found unit assigned inside it. State 2 counts to more than 1.
Tried: all orders of the states, early returns, inverted tests, getters with a byte difficulty, 0/2/3 roll helpers at each of three sites.
