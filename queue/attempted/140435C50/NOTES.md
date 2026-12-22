
## 2r-7a4c (claude), 2026-12-22 13:08:58Z

# 0x140435C50 notes

Quest callback: for each of the three difficulties whose quest record (player data +0x40 + i*8, record byte +0x36) has bit 1 or 2 set, sends 0x140366FF0 events removing the Hellforge Hammer (code 0x20686668) and the Mephisto soulstone (0x2073736D) with {difficulty, 1}; then if the player's inventory still holds a hammer (0x14032D450 with game byte +0x104) increments the counter at +0x30.

Closest try (best.cpp) is equal apart from 25 bytes of frame layout: the original puts the two 2-byte event locals in the caller home slots at entry+8 and entry+0x18 and saves rbx/rsi at entry+0x10/+0x20; we save at +8/+0x10 and put the events at +0x18/+0x20. Tried local order, scope, 4-byte and 8-byte event structs, an inline RemoveItem helper and extra parameters. The flag test needs `flags & 1 ? true : (flags & 2) != 0` to keep two tests.
