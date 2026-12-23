
## 2r-8hpw (claude), 2026-12-19 21:17:55

# 0x1402B13B0 DATATBLS_CalculateMonsterStatsByLevel (D2R form)

Codex MonsterTbls.cpp body with D2R changes: (nVersion, nMonsterId, nGameType, nDifficulty, nLevel, nFlags,
pMonStatsInit, nExpBonus). MonStats via 0x14006CAE0, MonLvl via 0x1402ADBC0 with the count read from
DataTables+0x1180 (inline DATATBLS_GetDataTables with the retail assert). Experience: short nExp += ApplyRatio(nExp,
nExpBonus, 100) when nExpBonus != 0, then NoRatio stores it as is, else ApplyRatio(dwXP, nExp, 100).
ApplyRatio is the verified body from 140293A70. Noratio stores: HP max then min falls out of the hoisted load;
A1/A2/S1 noratio as Codex order; elemental noratio writes nS1MinD/nS1MaxD (0x24/0x28), then nElDur.

## The one real finding
Without alias information every ratio pair reloads the monlvl value after the first store (1049 diff lines).
The original never reloads: it assumes pMonStatsInit aliases neither record. Declaring the parameter
`D2MonStatsInitStrc* __restrict pMonStatsInit`, or putting `__declspec(restrict)` on the two record getters,
gives the same output and brings it to 1-2 instructions of the original (250 diff lines, all register choice).
Whichever is the real cause is unknown; maybe the getters are declared restrict in Blizzard's headers.

## What is left (with __restrict)
In every block where the monlvl value is used twice (HP pair, A1/A2/S1 MinD/MaxD, elemental pair), the original
loads the second multiplier earlier (into rcx/ecx, before the first result's store) and multiplies it by the value,
keeping the value register alive; ours copies the value into rcx and multiplies by the multiplier. Index register
r8 and value r9 in the original are swapped in ours. Everything else (prologue, clamp, exp bonus, noratio paths)
matches.

## Tried without effect
- operand order in all three ApplyRatio products; __forceinline on ApplyRatio; C++17
- a local for the monlvl value, with and without a local for the second multiplier (both worse, 3148+ bytes)
- compute both results into locals then store (much worse without restrict)

## 2r-l34k (claude), 2026-12-23 21:48:34Z

## 2r-l34k, 2026-12-23: two compiles. Best 3084 vs 3085 B (distance 1001). Adding __restrict to pMonStatsInit on this best gave 3110 B, distance 1025.
