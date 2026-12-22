
## 2r-cl07 (claude), 2026-12-22 18:49:08Z

# 0x140296EC0 monster skill-use check (388 B)

Logic complete; 1 byte long (after the assert-string setup the tools remove). Only the monster-flag block differs.
The original checks `pMonsterData->nFlags & 0x600` through rcx, then on the null-data path re-tests the unit type (`cmp eax,1`), joins, and reloads pMonsterData into rax for the `nFlags & 2` test in the record lookup. Ours keeps pMonsterData in rax and goes straight on to the `& 2` test (the load is shared).
Tried: a flags helper returning the word or a bool, with and without the unit null check, a pData local, an explicit `else if (type != 1)` split, a helper that falls back to `type != 1`, a type local, a null check in the record helper. None stopped the shared load.
Callee 0x140284120 is still open but is a real call here (not inlined).
