
## 2r-l37k (claude), 2026-12-23 21:51:32Z

# 0x14042E700 MONSTERSPAWN_EquipAncientBarbarians (chat 2r-l37k, 2026-12-23)

D2R signature (pUnit, short nFirstClassId): index = classId - nFirstClassId into the 8-byte equipment table at
0x141733D00 (stride 3 entries), difficulty from the unit's game settings (0x140377340(pUnit->pGame, pUnit), kept in
memory, byte 4), a `nVersion = pUnit->nDataSet` local read before the level lookup (the loop's data-table assert uses
it), item record by code inlined (tables +0x258 hash via 0x1407D2F30, records +0x15C0 * 0x1C0, uber +0x88, ultra
+0x8C), quality `nFirstClassId != 0x2E9 ? 4 : 2`, 4 iterations. candidate.cpp has the verified 0x140377340 as a
static noinline copy (it compares equal).

Left: the original keeps pUnit in rdx across the call to 0x140377340 (it knows the callee leaves rdx alone: LTCG
interprocedural allocation), loads pGame into rax, and so differs from ours (pUnit read back from rdi) in a handful of
moves; the static noinline copy did not make our compiler do the same. Also nLevel/loop counter sit in ebp/r14 in the
original, r14/ebp in ours, and the item code is re-read from the stack copy in the original.
