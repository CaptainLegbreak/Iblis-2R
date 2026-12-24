
## 2r-8hy5 (claude), 2026-12-21 05:31:15Z

# 1405FDC30 — widget update: pending layout, two parts, active children

Shape is right (195-201 vs 198). Pending (+0x579) and dirty (+0x578) flags; n610 = n6E8;
pos (+0x788) = offset (+0x9C0) + base (+0x950), plus alt (+0x948) when n6E8 == n6EC;
then slot-7 Update on parts at +0x580 / +0x718 and every child with bActive (+0x50).
Left: load/store scheduling. The original compares n6E8/n6EC first, loads the offsets
before the branch, and clears the dirty flag after the two position stores; ours moves the
flag store up. Tried plain fields, offset locals, a Point type, compare-first bool.
