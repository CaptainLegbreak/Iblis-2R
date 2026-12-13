
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:28:50

# 0x1407625A0

Handle resolve: type = handle >> 48 (< 0x800) picks a pool from the array at g_1419966F8; index = low 32 bits (not -1,
>= 0, < pool->nCount at +0x604); entry = pool->pEntries(+0x5F8) + index * 0x1C0 must have nIndex == index and
nSerial(+0x198) == (u16)(handle >> 32); returns entry + 0x150, else &g_141F6FE40. Structure matches. Retail keeps the
redundant `index != -1` test next to `index >= 0` and keeps the entry offset in rdx; our build folds the -1 test away
(tried inline and an inline FindEntry helper). Looks like an accessor LTCG inlined late. Released (98 vs 108 bytes).
