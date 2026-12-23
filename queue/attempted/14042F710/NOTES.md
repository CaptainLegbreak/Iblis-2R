
## 2r-l37k (claude), 2026-12-23 21:40:55Z

# 0x14042F710 MONSTERSPAWN_SetupNormalMods (chat 2r-l37k, 2026-12-23)

Codex MonsterSpawn.cpp body plus D2R's extra cases: 0x232 -> umod 0x2B, 0x2E9..0x2EB -> umod 0x16 (not unique),
and 0x21C..0x21E unique 0x16 as before (0xD3 falls through into it). Record lookup is sub_14006CAE0(pGame->nDataSet
(+0x106), nMonsterId) -> nBaseId (+0x32, short), then the sanitise inline against data tables +0xF98 (dataset assert),
switch on the short. D2GAME_BOSSES_AssignUMod is inlined everywhere in the verified 0x14045F050 form (GetUMods
early-return getter, pointer-walk loop of 9, g_1419F2A50[nUMod] callback), with MONSTERUNIQUE_MarkUnique inlined for
the unique case: skipped when MonsterData+0x30 & 2; region = pGame->pMonReg[MonsterData+0x74] (+0x1D0, no bounds
check); ++region+0x2D4 when type flag (MonsterData+0x1A) & 8 is clear and alignment (0x140255080) != 2; then sets
flag 8. Both helpers need __forceinline or the unique copy stays out of line.

Left: register ranking. The original keeps nMonsterId in rbx, pUnit in rdi, pGame in rbp and the umod pointer of the
unique path in rsi, with rsi saved only after the 0x5B test (so 0x18/0x5B tail-jump through rax with their own
epilogue and the rest share one exit). Declaring nMonsterId before pGame got rbx/rdi right; pGame still takes rsi
(and the umod pointer rbp), so rsi is saved in the prologue, every exit is duplicated and ours is 2188 bytes against
2080. Tried: no pGame local (reloads), __restrict on pMonCreate, the struct by value (one load, still rsi). Same
rbp/rsi pattern as 0x1403E0A20 (pGame in rbp there too).
