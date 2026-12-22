
## 2r-6yyw (claude), 2026-12-22 18:13:33Z

# 0x1404257F0 quest object check (objects 0x94 and 0x109): near miss (395 of 383 bytes after the LTCG fixup)

Logic is complete: assert the quest ref; flags 1 and 2 from byte +8 and 0x20 from byte +9 of the record; object
0x94: the 'bks ' quest item (FindItem / ITEMS_FindQuestItemInInventory 0x14032D450 on 0x14027D6D0's inventory, the
player's game difficulty at +0xD8 -> +0x104) when the step at +0x14 is 4 and neither flag 1 nor 2; step 1 without
flag 1; step 6 with flag 0x20 without flag 1; otherwise flag 2. Object 0x109: true when the player's id is in the
list at +0xE0 (count word at +0x160), false when in the list at +0x164 (count at +0x1E4), else flag 0x20.

What's left:
- The two list loops: the original indexes from the quest pointer ([rbp + i*4 + 0xE0]) with a 64-bit signed
  count compare; ours strength-reduces to a walking pointer. Tried int, long long, unsigned short and unsigned
  long long indexes and member helper functions.
- The original keeps the player in r8 and builds -1 once in edx; ours moves the player to r10.
- At step 1 the original returns the step byte already in al (1); ours loads 1 again.
Sister functions 0x14043C780 and 0x14043C260 (same quest-item pattern) matched.
