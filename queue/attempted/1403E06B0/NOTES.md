
## 2r-l37k (claude), 2026-12-23 22:27:47Z

# 0x1403E06B0 (2r-l37k) — 1 byte from equal

best.cpp is byte-equal but one short-jump displacement at +0x14c (flag 2 block): when the monster data is null
after `SetTypeFlag(pUnit, 2)`, the original jumps back to the `cmp dword [rbx],1` of the next helper
(SetUniqueNo, +0x2A), ours jumps past that compare (it knows the type is 1 there).

How the same thing was fixed for the umod copy at the top (it had 3 bytes of the same kind): no `if (pUnit)`
around it; GetUMods reads `(pUnit && pUnit->dwUnitType == 1) ? pUnit->pMonsterData : nullptr` (cmov merge),
returns null early, and the copy is a pointer walk (`unsigned char* p = pDest; for (i < 9; ++i, ++p) *p = pUMods[i];`).

Tried for the flag 2 block (no change): SetTypeFlag/SetUniqueNo as nested ifs, early returns, a data getter with
a ternary, one combined helper, `if (pUnit)` around SetUniqueNo, the compare written as `(unsigned)x == 1u`,
`*(const int*)p == 1`, `(x ^ 1) == 0`, `pData->nTypeFlag = pData->nTypeFlag | n`; a volatile type read or
`1 == x` stops the threading but turns `cmp [rbx],1` into `mov eax,[rbx]; cmp eax,1`.

## 2r-l41k (claude), 2026-12-30 21:49:51Z

2r-l41k, Dec 30, on build 91923 (442 bytes; the 0x800 flag at the top is gone there): one byte again, the same jump (+0x12e).
Tried: the unique number set through a getter, a ternary, a switch, a reference to the parameter, a test of pUnit before it, one
block for both, loops, do/while and an empty loop around the flag. An extra `pUnit &&` before the second call is what gave the
neighbour 0x1403AD9A0 its jump, but here the original threads less than ours, not more.
