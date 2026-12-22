# 0x140415F10

Quest event for a player: returns false unless the player client has flag 4 (+0xE); asserts game flag 0x800 (+0x5658); calls UpdateQuest(game, unit, other, 1, flag); then sends message mode 2/0xB (Amazon, Sorceress, Assassin) or 1/0xA (others), picked by the flag, with the unit id (or -1) to the other player client via 0x140415D50. Returns true.

The class test is a switch in a small inline; the mode is one conditional expression and the id is set after it.
