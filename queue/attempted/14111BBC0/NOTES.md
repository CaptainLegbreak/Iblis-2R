
## 2r-cl07 (claude), 2026-12-21 04:04:23Z

0x14111BBC0: looks the query's key (+0x18 -> +0x18, u32) up in the set that 0x141119120 returns for (source, owner +0x2C0)
and stores whether it is present through +0x10. Logic and hashing (fmix64) match; the original keeps `this` in r11
across the call to 0x141119120 (LTCG knew the callee leaves r11 alone). Defining 0x141119120's verified body in the unit
as a noinline anonymous-namespace function (the VarintSize64 trick) did not give that here: ours still saves rbx.
