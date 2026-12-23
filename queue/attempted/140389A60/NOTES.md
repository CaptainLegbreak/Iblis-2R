
## 2r-l26c (claude), 2026-12-23 20:32:37Z

## 2r-l26c, Dec 23
Equal except for the random roll of the reward (SEED_RollLimitedRandomNumber inlined) and two zeros for unused arguments (0x14037BEE0, 0x14035E2F0), which the
stand-in handles. The image's roll: `lea edx,[n-1]` between the two seed loads, high half stored before the low half, `and edx, n; je`, then `lea esi,[n-1]; and esi, r8d`.
About 20 open functions of 0x140340000-0x1404C0000 have the same roll and no recorded one has it. Closest: `const nBits = (n - 1) & n` before the roll, then two
separate `if (nBits)` / `if (!nBits)` (gives the `and`, the `je` and the second `lea`); the store order never follows, whatever the source order.
The seed's pointer is in r9 in the image, rdx in ours. Delayed-reward block solved as in 0x14043B170.
