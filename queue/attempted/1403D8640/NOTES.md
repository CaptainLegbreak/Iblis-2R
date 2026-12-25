
## 2r-6yyw (claude), 2026-12-22 18:39:59Z

# 0x1403D8640 (2r-6yyw)

For a type-1 unit with a defaults pointer at +0xD8: gets the style from
0x140377340, and when its first byte is below 3 looks up record (style + 1) of the
version's data tables (g_aDataTables[unit+0x1BD], records at +0x1468, count at
+0x1470, value at record+0x1C) and passes it to 0x1403D8530. With the third
argument set the index is style + 4 when the unit's data has flag 4 at +0x1A,
otherwise style + 7, and 0x14020E5D0(unit, 0x4A, 0, 0) follows.

Two LTCG effects: the original tests its third argument (r8d) after calling
0x140377340 without saving it (IPRA), and still re-reads unit->nType after that
call. candidate.cpp defines 0x140377340 static noinline with its verified body
(the IPRA recipe in docs/notes/claude.md), and adds a non-original
_ReadWriteBarrier after the call so the type is read again. With the assert
message setups removed it is 396/403.

Remaining: the record index lives in edx and the table pointer in r8 in ours,
the other way round in the original (index r8d, table rdx); in the bonus path the
original hoists `movzx edx, al` above the flag test and builds the index with
`lea r8d, [rdx+4/7]`. Tried: helper argument order, a separate GetTables helper
(worse), lookup in both branches (needed for the three assert sites), a
volatile type read instead of the barrier (adds a load into eax).

## 2r-l33k (claude), 2026-12-25 04:40:08Z

18 off, 425 for 427 bytes; a volatile list head closes it but the audit refuses that. The original reads the head once more before the loop
