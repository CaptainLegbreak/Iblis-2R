# 1403B72B0

## Round 32 slot selection

- Ranked list rank 30, table 0x000000014164C5B8 section .rdata family D2Game.
- Slot index 32 VA 0x00000001403B72B0 size 950.
- Nearest matched slot 33 VA 0X00000001404517E0 size 759, gap 20.11%. Second-nearest matched slot 34 VA 0X0000000140453730 size 920, gap 3.16%.
- Matched slots in same table are unnamed D2Game handlers; nearest matched neighbours 1404517E0, 140453730, 140453AD0, 140453E70 use the D2Game event-handler style with game/event/unit/target/damage/skill id/skill level/owner fields.
- Pre-build facts: target reads skillId from arg6 [rsp+0x98], skillLevel from arg7 [rsp+0xa0], coords pointer from arg9 [rsp+0xb0]; uses 14006CD90 skill record, 1402C1610 calc, 14027D6D0 inventory, 140285100 grid, 140284320, 140280BD0 (claw), 1402820E0, 1403772D0 unit lookup, 14046AEC0 skill packet. Two D2_ASSERT sites: version in 1..3 and non-null pUnit in the no-coords branch.

## Round 32 result

- Guessed name: `sub_00000001403B72B0` (D2Game skill event handler; signature 9 args with game, event, unit, target, unused5, skillId, skillLevel, ownerGUID, coords).
- Target: 950 bytes, 244 instructions.
- Attempt 1: initial source 901 bytes, 227 instructions (DIFF; missing pUnit assert block).
- Best attempt (real attempt 2): candidate.cpp 966 raw bytes, 952 after 2 LTCG dropped-argument setup removals, 241 instructions; DIFF 2 bytes over stripped target. Frame is 0x50 vs target 0x40; registers differ (pTarget r12 vs rsi, skillId esi vs ebp, pGame r14 vs r13); pItem1 spills vs target r12. Not EQUAL; no audit/claim/submission.
