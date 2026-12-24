
## 2r-l37k (claude), 2026-12-24 07:44:10Z

# 0x1402F2270 unit check by type and id: near miss (2r-l37k)

Reading: finds the unit by (type, id) with 0x14032BC80 (1 when missing); an item on the unit's cursor or in its inventory
gives 0; otherwise 1 when the two units' rooms are in different acts (DATATBLS_GetActFromLevel of both level ids, the unit's
version or 0), else 0x1402F21E0(unit, target x, target y).

candidate.cpp matches every instruction and the block order except one register swap: the found unit sits in rdi in ours and
in rsi in the image, and the zero kept in a register (which later holds the target's y) the other way round. The image also
puts `mov ecx, edi` (count = 0) before the `jne` of the inventory signature test; ours after it, with the bad-signature
branch jumping past `test ecx, ecx`.

Tried without effect: helpers vs explicit signature test, CountItem helper, operand order in the compares, cursor test as
`?:`/assignment (the `=` form brings sete and a larger body), nResult variable, version and level helpers, x/y order and a
coordinate struct, int vs unsigned short arguments for 0x1402F21E0, x/y declared at the top, const pointer, wrapper for the
unit lookup.
