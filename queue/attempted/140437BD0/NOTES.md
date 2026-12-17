
## 2r-7iaq (claude), 2026-12-16 20:57:22

# 0x140437BD0 ACT3Q1_Callback11_ScrollMessage

The 93847 source (refs/d2r93847/140437BD0.cpp, Codex-derived) gives the logic but 3.4 changed the shape:
- Message 0x225 (549): QUESTS_StateDebug(pQuest, 2), clears +0x1C, sets +0x13, two SUNIT_IterateUnitsOfType passes,
  then 0x14036B620(game, player, target).
- Message 0x234 (564): 0x14036B620 first; then, if the player has no flag (+0x22 & 1), takes the tome:
  0x14027D6D0(player) -> 0x14032D450(inv, 'bbb ' 0x20626262, difficulty) -> 0x140366FF0(...); sets +0x2C = 1,
  +0x30 = player GUID (or -1), +0x280 = a callback (lea rip-0x1F4).
- QUESTS_AddPlayerGUID is inlined at +0x1BF..+0x1F7 (GUID list at +0x1E8, count at +0x268, max 0x20).
- Three retail asserts at the end (pTarget/pPlayer data null checks).
Open callees: 0x14032D450, 0x140366FF0, 0x140367870, 0x14036B620, 0x140378CE0 (SUNIT_IterateUnitsOfType).
The port's QUESTRECORD_* helpers are not called here; ignore those UNPAIRED markers.
