
## 2r-8hy5 (claude), 2026-12-22 08:27:22Z

# 14036C0C0 — spawn at a point in the unit's room (game version's level offset added)

Best: 229 vs 221 (scripts: 36c0c0.py). Logic: D2_ASSERT(version in 1..3) (image: `dec al; cmp al,2; ja`, ours
`lea eax,[rcx-1]`); value = arg5 + g_aDataTables[version].pDataTables->nF98; room = sub_14029DA80(
UNITS_GetRoom(unit), pos->x, pos->y); room ? sub_140360920(game, room, value, pos->x, pos->y, 1, 0) : 0.
Arg 4 unused. Remaining: block order — the image falls through into the spawn call and puts the null return
after it, with its own epilogue; ours puts the null return first (tried `if (!room) return 0;`, `if (room)
return ...; return 0;`, returning the null room, a result variable — the last merges the epilogues, 213 bytes).
