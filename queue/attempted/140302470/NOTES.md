
## 2r-l41k (claude), 2026-12-30 11:34:20Z

0x140302470 (703 bytes, a player's command that is tried again later). Same shape as 0x140303A10, 0x140301040 and 0x1402FC860, which
are matched. Everything is equal except one swap: ours keeps the game in r15 and the new list node (and the command's int at +0x10)
in r14, the original has them the other way round (21 of 177 instructions, all from that swap).
What was needed so far: noalias on 0x140301920, a copy of the command for that call, the shared pointer made before the closure, a
lambda (or the game through a reference) for the closure, the waiting list as a reference.
Tried without effect on the swap: order of the locals, by-value and reference parameters, helpers around the call, insert helpers of
the list, other closures, 4 walks of 1 to 3 minutes.
