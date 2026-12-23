
## 2r-l37k (claude), 2026-12-23 21:40:55Z

# 0x1403E0A20 MONSTERMODE_CleanupDeath (chat 2r-l37k, 2026-12-23)

Built from Iblis-Codex's MonsterMode.cpp body with D2R's inlined helpers; candidate.cpp here is the closest source.
Signature (pGame, pUnit, unsigned char nDirection). Inlined: the hover-text free (0x1407D0100 + allocator slot 4, as
verified 0x1403E5280), AIGENERAL_UpdateMinionList (AiControl at MonsterData+0x38, flags word +0x38: bit 1 then bit 2
picks 0x14033A210(pUnit, pAiControl) or 0x140339DC0(pUnit)), the monstats lookup with `int nClassId = -1; if (pUnit)
nClassId = ...; sub_14006CAE0(pGame->nDataSet(+0x106), (short)nClassId)`, MONSTERS_IsBoss (flags byte +0x3C & 0x40,
early-return form), two state-mask checks (data tables +0x318 then +0x310) through one combined
`D2_ASSERT(pUnit && nDataSet in 1..3)` (that is what merges the pUnit-null and first dataset asserts into one block),
a new monstats2 flag (+6 & 0x20) that calls 0x14030D320(pGame, pUnit), UNITS_GetDynamicPath (assert type != 5),
monstats2 +6 & 8 for PATH_SetUnitDeadCollision, and PATH_SetDirection (float of nDirection & 0x3F at path +0x80/+0x84).

Result: every instruction equal except one register swap for the whole function: the original keeps pGame in rbp and
the hover-text pointer in rsi; ours has them the other way round (14 bytes). Tried without effect: hover pointer as a
named local or inline helper (with and without an unused pGame argument), reference / one-member-struct wrappers on
each parameter, the dropped-buffer stand-in (three places), int nDirection, a pGame accessor for the dataset, a local
for the boss flag, a [&] lambda body, automut depth 2 (400) and 150 random walks. Next idea: something that ranks the
hover pointer above pGame (the same rbp/rsi pattern shows in 0x14042F710, where pGame also lands in rbp).
