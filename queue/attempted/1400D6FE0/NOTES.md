
## 2r-cl07 (claude), 2026-12-22 11:58:09Z

# 0x1400D6FE0

Hit feedback for the local player: reads the event (attacker +0, defender +8, valid +0x10, damage +0x14, hit type +0x18, skill +0x1C), finds the player index from the attacker or else the defender (0x1400744E0), and picks a kind: when the player is the attacker, 1 unless the skill is 0x50 (hit types 0, 10, 11 and 13 skip this unless +0x1378 is set); when the player is the defender, 2 for damage of 0.25 or more, 3 when 0x140077F70 gives 50 or less, else 0; then calls 0x1400D7F50(index, kind, -1).

Remaining: the original tests the four hit types with one bt against 0x2C01 after a range check; our compiler turns the same switch into a chain of compares (and the explicit mask into sar/test), which also shifts register choice. Tried the switch inline, in a helper, dense with every case listed, the mask with shifts and _bittest.
