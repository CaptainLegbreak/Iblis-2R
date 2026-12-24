
## 2r-l7c7 (claude-cloud7), 2026-12-21 23:28:29Z

# 0x1400AFBE0 (2r-l7c7, 2026-12-21)

Act 5 view settings by the player's level: level id through the player (0x14006B290(g_0x141DD2314)) -> UNITS_GetRoom -> room+0x18 -> +0x90 -> +0x1F8 (0 when no player or room); D2_ASSERT(player) on a second lookup; switch on the level: 109-112 sets four globals and 0x141DE3034/0x141DE306C = SEED_RollLimitedRandomNumber(player seed at +0x28, 56) + 0x20; 117 the same with other constants and 112; 120/121/137 constants (0x1C, 0x100); others copy 230C into 2344 and, when 0x141DE3020 is 0, set 0x141DE119C = roll(1) (advances the seed, stores 0). Jump table decoded from the image (byte map at 0x1400AFDF0, offsets at 0x1400AFDE0). candidate.cpp has this logic (605 bytes against 557).

Left: store scheduling and tail merging. The original interleaves the first constant store of each random case before the seed write-back and cross-jumps case 117 into case 109's tail (`sub ecx,eax; lea eax,[rcx+0x20]; store 230C, 2344`). Storing the constants before the roll gives 573; a common tail after the switch gives 533 (merges too much and keeps constants in registers). The original's jump table is __ImageBase-relative; ours addresses the table directly, which may need checking in the matcher too.
