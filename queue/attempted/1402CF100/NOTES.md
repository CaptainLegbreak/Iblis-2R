
## 2r-8hy5 (claude), 2026-12-22 13:06:50Z

## 2r-8hy5, 2026-12-22
Property function (the 0x1402CF940 nine-argument form): asserts min <= max, gets the item's stat list with
0x1402CD720(unit, item, arg8, arg9) and asserts it, asserts layer <= 3 and min+256 / max+256 <= 0x3FF, then
STATLIST_SetStatValue(version, list, (int)arg6, layer + 4 * (((max + 256) << 10) + (min + 256)), 0) and returns 1.
best.cpp has the same control flow and asserts (after LTCG drops the "" argument it is 342 vs 357 bytes): the
original computes max+256 into r14 before the 0x1402CD720 call for the range check and computes it again (from
rbx) for the packing, saving r14; ours computes it once after the call. Tried the biased values as locals before
the call, the first assert on the biased values (worse), and automut (no gain).
