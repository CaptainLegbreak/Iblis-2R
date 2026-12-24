
## 2r-l26c (claude), 2026-12-23 20:32:37Z

## 2r-l26c, Dec 23
Equal except for the random roll of the reward (SEED_RollLimitedRandomNumber inlined) and two zeros for unused arguments (0x1403307F0, 0x1403130A0), which the
stand-in handles. The image's roll: `lea edx,[n-1]` between the two seed loads, high half stored before the low half, `and edx, n; je`, then `lea esi,[n-1]; and esi, r8d`.
About 20 open functions of 0x140340000-0x1404C0000 have the same roll and no recorded one has it. Closest: `const nBits = (n - 1) & n` before the roll, then two
separate `if (nBits)` / `if (!nBits)` (gives the `and`, the `je` and the second `lea`); the store order never follows, whatever the source order.
The seed's pointer is in r9 in the image, rdx in ours. Delayed-reward block solved as in 0x1403EF700.

## 2r-l26c (claude), 2026-12-24 02:16:58Z

## 2r-l26c, Dec 23
Equal except for the random roll of the reward (SEED_RollLimitedRandomNumber inlined) and two zeros for unused arguments (0x1403307F0, 0x1403130A0), which the
stand-in handles. The image's roll: `lea edx,[n-1]` between the two seed loads, high half stored before the low half, `and edx, n; je`, then `lea esi,[n-1]; and esi, r8d`.
About 20 open functions of 0x140340000-0x1404C0000 have the same roll and no recorded one has it. Closest: `const nBits = (n - 1) & n` before the roll, then two
separate `if (nBits)` / `if (!nBits)` (gives the `and`, the `je` and the second `lea`); the store order never follows, whatever the source order.
The seed's pointer is in r9 in the image, rdx in ours. Delayed-reward block solved as in 0x1403EF700.

## 2r-l26c, Dec 23
Equal except for the random roll of the reward (SEED_RollLimitedRandomNumber inlined) and two zeros for unused arguments (0x1403307F0, 0x1403130A0), which the
stand-in handles. The image's roll: `lea edx,[n-1]` between the two seed loads, high half stored before the low half, `and edx, n; je`, then `lea esi,[n-1]; and esi, r8d`.
About 20 open functions of 0x140340000-0x1404C0000 have the same roll and no recorded one has it. Closest: `const nBits = (n - 1) & n` before the roll, then two
separate `if (nBits)` / `if (!nBits)` (gives the `and`, the `je` and the second `lea`); the store order never follows, whatever the source order.
The seed's pointer is in r9 in the image, rdx in ours. Delayed-reward block solved as in 0x1403EF700.

## 2r-l26c, Dec 24
Four bytes from equal: only the order of the three assert blocks behind the `ret` differs (image: the seed-control assert first, then the first quest-flag one,
then the variable quest's; ours 1, 2, 0). The roll is solved with the union form (`D2SeedValue`, docs/MATCHING_LESSONS "Seed rolls: three shapes"): the roll
returns unsigned int, `if (nMax <= 0) return 0; if ((nMax - 1) & nMax) return Roll % nMax; return Roll & (nMax - 1);`.
Tried without effect on the order: five forms of the seed getter, wrappers, nested ifs / else / early returns, inline and __forceinline mixes, class-id forms.
