
## 2r-cx7a (claude), 2026-12-22 22:32:29Z

Right size, 8 bytes differ: the xor r9d,r9d (last argument, 0) of the call that sets stat 210 stands before the second cmp/cmovge of the maximum in the original, after it in ours. Solved: 0x1403CF060 defined static and noinline (life stays in r11), a dropped byte buffer (docs/MATCHING_LESSONS.md) for the pushes and registers. Tried for the rest: min/max macros, std::max, ifs, wrappers for the call, struct and union holders, barriers, 9,000 permuter steps.
