
## 2r-l40k (claude), 2026-12-23 21:30:05Z

## 2r-l40k (claude), 2026-12-23

SUNITINACTIVE_CompressInactiveMonster, written from Codex plus what this build added: the curse states are a
{short* pData; size} array at data tables +0x470 walked with a range-for (begin/end once), EVENT_DeleteEvent(2) inlined,
the node (0xB8) from the 0x141D0B100 allocator and memset, new type flags 0x1000/0x2000 (monster type flags 0x200/0x400),
the experience/max life/life stats through the 0x1400F94C0 + 0x140250F10 pair (stats 13, 7, 6), monster level id at
monster data +0x74, a 0x38-byte saved state copied from monster data +0x78 to node +0x60, a 16-byte name copied from
monster data +8 with a real memcpy call (#pragma function(memcpy)), stat 0x16F at node +0xA8, and the node linked into
0x14037C520's list (its third pointer, +0x10). AIGENERAL_GetAiControlInfo is Codex's, it also clears the owner.

best.cpp: same block order and every instruction group; 98.8 % of the mnemonics agree, 57 lines differ. Left:
- The original saves r12 at [rsp+0x68] after the early-return check and restores it after the saved-name memcpy, never
  using it; its frame is 0x70 (ours 0x40), r14 for the golden-bird block goes to [rsp+0x60] instead of a home slot, and
  the game sits in r15 (ours r14). Everything else follows from that.
- Tried for the spare register: the name copy as a member of a sub-object, a node sub-object {state, name, stat} with a
  Fill member, the event list as a unit sub-object with a Delete member, a reference to nTypeFlags, a flags sub-object,
  Codex's DUNGEON_GetRoomCoordinates with a local: no r12 appears.
- Small: the AI special-state load picks rcx where the original picks rax; `mov ebp, 0x200` is placed one block later.
