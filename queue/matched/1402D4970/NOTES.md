# 0x1402D4970 flag an item and update the unit that takes it

- An item (type 4 with item data) gets item flag 0x10. A non-null item in a mode other than 0 stops here.
- When 0x14022ED30(item, unit) is non-zero: 0x1402CF510(items version, item, unit, 0),
  0x1402D2280(game, unit, 0), 0x140262540(unit), then the unit's secondaryFlags get 1, and 2 for players.
- The two flag ors are separate read-modify-writes on memory in the original. Writing them inline lets
  MSVC keep the value in eax; an inline helper with its own null check (SetSecondaryFlag_1402D4970) gives
  `or dword ptr [rbx+0x128], n` twice.
- 0x14022ED30 and 0x1402CF510 had no prototype in the tree; declared from their register use.
