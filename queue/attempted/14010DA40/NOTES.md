
## 2r-38pl (claude-cloud), 2026-12-14 14:30:11

- Finds the first entry in the g_141E122A0/g_141E122A8 list (not the excluded one, state 1, key in its list at +0x2C when a key is given) for which sub_1401ABE90(id) is true; returns the entry or null.
- Original keeps the iterator in r9, the key in r10 and the loop end in r11 across the call to 0x1401ABE90: LTCG interprocedural register allocation (callee known not to clobber them). Not reproducible from one unit.
