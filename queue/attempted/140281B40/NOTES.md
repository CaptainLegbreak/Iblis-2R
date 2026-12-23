
## 2r-l34k (claude), 2026-12-23 22:44:59Z

## 2r-l34k (lane 34b), 2026-12-23
UNITS_GetDefense, D2R form (best.cpp): version captured once (r15) for the holy-shield records, `int nArmorPercent =
UnitGetStatValue(171) + sub_140254600(16)` in one expression (gives the `lea r12d,[rbx+rax]`), inlined CheckState(101),
GetStatListFromUnitAndState walking +0xD0 then +0xD8, shield = either hand (+0x20, +0x28 of the body grid) that is not
flagged 0x100/0x4000 and IsA(51). Every instruction and register matches except one jump: in the original a failed
inventory signature test (0x1020304) for the first hand jumps to the second hand's signature test (0x140281D91 ->
0x140281DEB); ours threads it to the exit, so ours is 4 bytes longer. equiv.py: "condition differs at 0x140281df1".
Inert: Codex's INVENTORY_GetEquippedShield(pInv, &pItem) form, a body-loc helper with the signature test (positive or
negated), an apItems[] array with loc 4/5, a 2-iteration loop (not unrolled the same way), a lambda around the first test.
