
## 2r-c1a7 (claude-cloud-c1), 2026-12-16 15:06:17

# 0x1402DD4B0 — record a source unit's id and type as stats on a unit, flag a missile source

pSource null: nothing. Otherwise, with pUnit set, sub_140254220(pSource->nVersion, pUnit, 0x162, id, 0) and
(…, 0x161, type, 0); then if pSource is a missile (type 3) with missile data, sets flag 8 at data+0x1C.

Status: released (not equal). candidate.cpp matches the prologue, both calls and the flag load/or/store
(the load/or/store, not `or [mem], 8`, comes from Get/Set flag helpers that each check type 3 and the
missile data).

Left over: the original loads the type into eax at the end of each branch (`mov eax,[rbx]` after the
calls, `mov eax,[rdx]` when pUnit is null) and joins at `cmp eax, 3`; ours compares memory once after the
join. Tried: both arms duplicated (sinks the version read into the branch), a type local set in each arm,
SetStat helpers with their own pUnit check, extra pSource null tests, GetMissileData helper, outer type check.
