
## 2r-l37k (claude), 2026-12-23 21:40:55Z

# 0x14042DB70 MONSTERMODE_UpdateModeAttackStats (chat 2r-l37k, 2026-12-23)

Codex MonsterEval.cpp body, D2R shape: the game settings come from 0x140377340(pUnit->pGame(+0xD8), pUnit) as an
8-byte struct (nValue = dwGameType, byte 4 = difficulty, byte 5 = 1 for classic, byte 6 = nGameType); gameType =
byte6 || nValue; the players bonus (stat 100) is SUNITPROXY_GetDifficultyScaledBonus on that difficulty with the table
at 0x141733C78; DATATBLS_CalculateMonsterStatsByLevel takes (nDataSet, classId, gameType, difficulty, level, flags,
&init, 0). The classic reduction and the bonus are `if (byte5 == 1) { if (difficulty && nAlign != 1) reduce } else
if (bonus) add`. Switch needs `case 4: default:`. Codex operand order in the sums (default init + skill, 7/8
skill + init) is what keeps the cases apart; swapping merges their tails. Element loop: hoist `nVersion =
pUnit->nDataSet` before the element switch and call STATLIST_SetStatValue(nVersion, ...) directly.

Left (ratio ~0.92 instruction by instruction): the frame is 0xE8 against 0xD8 and the locals sit at other offsets;
the bonus table is read through `lea rdx, table` where the original uses __ImageBase + rva (sized/const/unsized
declarations made no difference); the seed's two stores come after the modulo's mul in ours, before it in the original.
`int gameType = 1; if (!byte6 && !nValue) gameType = 0;` is what moved nMode out of r14 into memory as the original has.
The players clamp must be `players < 1 ? 1 : players` (cmovl). DATATBLS_CalculateMonsterStatsByLevel 0x1402B13B0 is
still open (its own notes: __restrict on the init pointer).
