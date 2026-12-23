
## 2r-l35k (claude), 2026-12-23 21:40:40Z

# 0x140330740 D2GAME_DropItem (2r-l35k)
Byte-equal but for one instruction: our `xor r9d, r9d` for argument 3 (nUnused, r9) of 0x14035D020. The original never sets r9,
and neither do any of the 16 other call sites of 0x14035D020 (in 0x14030EDD0, 0x140317DB0, 0x140331380, 0x14035E190 x4,
0x140391940 x6, 0x1403B8700 x2); its verified body never reads nUnused. ltcg_prove only covers rcx/rdx/r8, so the entry
`0x000000014035D020 dropped [3]` has to go into build/ltcg_dropped_args.json; then best.cpp should be EQUAL as it stands.
What it took: Codex D2GAME_DropItem plus D2R's inlines: UNITS_InitializeStaticPath (Codex form, D2CoordStrc by value),
UNITROOM_RemoveUnitFromUpdateQueue, the client loop with the next client prefetched (`pNext = pClient ? pClient->pListNext : nullptr`
at both ends), a range-style loop copying the room before UNITS_GetRoom, one combined assert on the player
(`pPlayer && type == 0 && pClient matches`: the original merges them into one block), the quest arg struct of 0x48 bytes
(frame size), QUESTS_StatusCycler with the quest item difficulty check reading through the arg struct.
