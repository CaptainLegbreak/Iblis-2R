
## 2r-l40k (claude), 2026-12-24 09:01:32Z

# 0x1409AA7B0: pm_api::PlatformInstance, create a device on one adapter (callee of the matched 0x1409AA990)

best.cpp has every instruction in the original's order; only register roles differ (ours pushes rbp where the
original pushes rdi): pAdapter rdi/rsi, the entry rbp/rdi, the device set rdi/rsi, the bucket slot rsi/r14
(ours/original).

What it took:
- 0x1409AAE80's verified body as a `static __declspec(noinline)` copy (the original keeps nApi in r11 across it);
- the result written field by field into the return value in each branch (1, 0, 0), a `goto Report` when the found
  entry is unsupported;
- the set insert written out (fmix64, chain walk, node from the allocator, ++size, 0x1409AB750);
- the two report calls in an if/else with their own strings (a conditional string gives cmov).

Tried with no change to the registers: vecgen vanish (all kinds). equiv.py refuses because the DA90 call goes to the
unit's static copy.
