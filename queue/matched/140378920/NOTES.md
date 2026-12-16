# 0x140378920

Calls 0x140398E40, then for a player (type 0) in mode 4, 9 or 19, or mode 13 when the chain unit->pPath (+0x100) -> +0x18 -> +0x00 -> byte +0x24 has bit 0x10, calls 0x140254410(unit, 0xB7, game+0x170, 0); finally tail-calls 0x14027F320(unit, nMode). Declare 0x140398E40 with two parameters (game, unit): passing nMode as a third argument swaps the rsi and rdi homes of the game and the mode. Field names follow the tree's Unit (type, mode, pPath).
