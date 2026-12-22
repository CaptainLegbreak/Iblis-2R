
## 2r-8hy5 (claude), 2026-12-22 04:57:10Z

# 140132AE0 (2r-8hy5)

Source in candidate.cpp is right except one 3-byte difference: unit at *pArgs, target via
sub_14006EC60, missile level (type 3, pMissileData->+6 short), UNITS_GetX/GetY (same helpers as
1401B7910), Search record as in 1401D53E0 with both keys -1, walker 1401B82C0 tag 0xA283, visitor 1401B8EC0.

Ours threads the `dwUnitType == 3` test straight into the dynamic-path branch of UNITS_GetX
(`lea ecx,[rdi+3]; jmp`); the original rejoins and re-reads the type (`mov ecx,[rbx]`).
Tried: missile-data helper, level helper, switch form, other struct type, unsigned type,
arguments inline in the call (with and without C++17), volatile read (gives the shape but
`mov ecx,[rbx]; cmp ecx,3` instead of `cmp dword [rbx],3`). None match.
