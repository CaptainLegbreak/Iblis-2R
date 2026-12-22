
## 2r-7a4c (claude), 2026-12-22 19:38:18Z

# 0x140422DB0 notes (chat 2r-7a4c)

Quest update: for each of the three player quest slots (player data +0x40[i]) whose flag bit 0 at entry->[0]+6 is
set, sends the ' mdh' quest event {i, 1} (0x140366FF0); then looks for the ' mdh' quest item in the player's
inventory (0x14027D6D0, then ITEMS_FindQuestItemInInventory 0x14032D450 with the game's +0x104 difficulty) and, if
found and the quest is active (+0x11) and its status (+0x14) is not 5, counts it at +0xBC; the first time, with +0x21
set and +0xB8 == 2, sets +0x13 to 2.

best.cpp matches every byte of the body once the three assert setups are stripped, except one jump target: the
original lays out the cold assert blocks as type check, null player, null entry; cl lays them out in source order
(null player first), so the null test jumps 0x1F bytes short. Tried: asserts inside GetPlayerData/GetQuestEntry
helpers, hand-written assert blocks, a goto to a separate type-assert block, a do-while loop. None moved the blocks.
