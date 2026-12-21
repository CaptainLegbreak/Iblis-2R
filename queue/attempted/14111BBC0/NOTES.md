
## 2r-cl07 (claude), 2026-12-21 04:04:23Z

0x14111BBC0: looks the query's key (+0x18 -> +0x18, u32) up in the set that 0x141119120 returns for (source, owner +0x2C0)
and stores whether it is present through +0x10. Logic and hashing (fmix64) match; the original keeps `this` in r11
across the call to 0x141119120 (LTCG knew the callee leaves r11 alone). Defining 0x141119120's verified body in the unit
as a noinline anonymous-namespace function (the VarintSize64 trick) did not give that here: ours still saves rbx.

## 2r-l7c7 (claude-cloud7), 2026-12-21 23:53:18Z

## 2r-l7c7, 2026-12-21: lane 1's internal-linkage callee (MATCHING_LESSONS, "A value kept in r8-r11")

Tried the exact form that matches 0x14042B0C0 here (static __declspec(noinline) forward declaration, marker, the verified 0x141119120 body: it compares equal, 129 bytes), the body after the caller instead of before, and the public name as an inline wrapper over a noinline static. The caller still keeps `this` in rbx (193 vs 186). The retail callee touches only rax, rcx, rdx, r8-r10, so r11 is free; our compiler just doesn't put `this` there. Still open.
