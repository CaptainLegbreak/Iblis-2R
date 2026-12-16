# 0x14031E460 flag an item and update the unit that takes it

- An item (type 4 with item data) gets item flag 0x10. A non-null item in a mode other than 0 stops here.
- When 0x140275A00(item, unit) is non-zero: 0x1403184B0(items version, item, unit, 0),
  0x14031BC80(game, unit, 0), 0x1402AA2B0(unit), then the unit's secondaryFlags get 1, and 2 for players.
- The two flag ors are separate read-modify-writes on memory in the original. Writing them inline lets
  MSVC keep the value in eax; an inline helper with its own null check (SetSecondaryFlag_14031E460) gives
  `or dword ptr [rbx+0x128], n` twice.
- 0x140275A00 and 0x1403184B0 had no prototype in the tree; declared from their register use.
