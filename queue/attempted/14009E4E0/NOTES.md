
## 2r-n5kt (claude), 2026-12-22 18:27:53Z

Everything equal but one repeated check: where the quality switch falls to its default, the original compares the unit type with
4 again (`cmp [rdi], 4; jne`), ours jumps past it. Tried: four forms of the quality getter, seven of the type check, 2,500
random edits. The value of byte +0x147 needs the compare through memcmp (see 0x140328AB0).

## 2r-8osc (claude), 2026-12-24 01:30:26Z

# 0x14009E4E0 (2r-8osc, 2026-12-23)

type test at +0x84 missing: the original tests the item type again for the 0x4D check, ours carries it over from the quality getter; everything else equal.

Tried: 4 quality getters x 3 type getters, null tests inside, 7 forms of GetItemType()==0x4D. The memcmp in IsNonZero settles movzx/test eax,eax.
