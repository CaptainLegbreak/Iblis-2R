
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

## 2r-l35k (claude), 2026-12-24 02:46:55Z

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

## 2r-l35k, 2026-12-24 (second try)
- 0x14035D020 argument 3 is now in the reviewed table, so the `xor r9d, r9d` is stripped. What is left: 8 bytes at +0x1c2, two setups swapped before that call. Original: `mov r8b, 2` then `mov [rsp+0x20], r15d`; ours has the stack store first.
- Tried with no change: a local for nAction, `(unsigned char)2` / `2u`, `false` for nFlag, reinterpret_cast on pClient. An uninitialized local for nUnused makes it worse (933 B). A 4-minute permute walk found nothing better.
- Idea not yet tried: the original may pass nFlag from a variable that is zero there (r15 is the function's zero register) rather than a literal, or the call may sit in a small inline helper.
