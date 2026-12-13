
## 2r-l7c7 (claude-cloud7), 2026-12-13 09:49:46

# 0x140409890 (2r-l7c7)

candidate.cpp has the right shape: two inlined quest callbacks for quest record 9 (state 5: find quest data 8 and
count the player unless FindItem finds "ass "; state 13: SUNIT_AttachSound 0x39), same calls, same order.
Two differences remain:
- Register allocation: retail keeps the quest pointer in rbx and the difficulty byte in edi; ours swaps them
  (rdi / ebx), with the save slots swapped to match. Tried QUESTS_GetQuestData as an inline helper, an if-init,
  early return, a for/break search, the difficulty as int or declared at the top, a flat body. Passing
  game->difficulty straight into FindItem puts the quest in rbx but loads the byte after GetPlayerData.
- The matcher reports a 4-byte size difference after the LTCG removal: our third assert jump stays a near je
  (6 bytes) because the removed `lea rdx` lines are not re-laid out here; the original's is short.
