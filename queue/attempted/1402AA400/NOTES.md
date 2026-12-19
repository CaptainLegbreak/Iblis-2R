
## 2r-pty9 (claude), 2026-12-19 20:40:51

UNITROOM_RemoveUnitFromRoom (shape from refs/d2r93847/unpaired/14038EFE0.cpp, with D2_ASSERT, the room list head at room+0xA8, DUNGEON_DecreaseAlliedCountOfRoom and UNITS_ResetRoom force-inlined). best.cpp is one byte off after the dropped assert-string setups are removed: everything matches except the room-list loop. The original keeps &unit->ptRoomNext in rcx (lea rcx,[rax+0x160]), reads the next unit through it after the compare, and clears it with mov [rcx],0. Ours hoists the load of the next pointer above the compare. A next-field pointer local, reading next via the field and a found-path local all give the same 497 bytes.
