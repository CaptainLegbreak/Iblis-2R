
## 2r-l7c7 (claude-cloud7), 2026-12-20 01:23:15

# 0x140089480 notes (lane 7, 2r-l7c7)

Contains the same inlined protection check as 0x140251160 (callback-in-module test against g_0000000141D68230,
scrambled through the nibble tables at 0x141717CC8/0x141717CE8 and 0x140078480/0x140078490 with a +4 -4 step,
compared with g_0000000141D68208->[0x11]) before an indirect call. Not attempted: the check's +4 -4 step folds in
our build (see 0x140251160's notes), so this family needs the right shape of the protection macro first.
