
## 2r-l38k (claude), 2026-12-24 03:23:32Z

# 0x1402B6D20 DRLGTILESUB_PlaceSubstGroup (D2R form of Codex 1.14d 0x0066FAD0), 1490 B

candidate.cpp is 19 bytes off after the PGO layout and the dropped argument (with `// iblis: tls:exe`, which the
inlined function-local static needs): two scheduling spots are left.
- Prologue: the image computes nPosX + nOffset as `mov eax,[r14]; add eax,[rsp+170h]`; ours loads the stack
  argument first. Writing the sum either way round, as two statements or unsigned changed nothing.
- Preset units: `add edx, r12d` (the y) comes before `mov r8d,[rbx+20h]` in the image; ours after.
climb.py: the only step it found past this is a _ReadWriteBarrier between tEvent.nX and tEvent.nY (refused).
D2R facts it uses (all checked against the disassembly):
- Arguments: (version, nX, nY, outdoor, subst group, lvlsub record, nOffset, group index). It ends by telling the
  listeners at 0x141E9DE68 (the 0x1402444F0 table, static initialiser + atexit 0x141524770 as in 0x1400C9960) about
  a 0x28-byte event {record, subst group, room, group, nX, nY}; the listener loop is 0x140252040's.
- Grid cells are 8 bytes; the D2DrlgGridStrc is 0x28 bytes with cells at +0x18, row offsets at +0x20. Record grids:
  tile types [4] +0x160, walls [4] +0x200, floor +0x2A0, shadow +0x2C8. Wall layer count is pLayerInfo+0x1C; the
  preset list is pLayerInfo+0x98 (mode +0, index +4, x +8, next +0x10, type +0x20, y +0x24).
- The count loop tests bit 27 with `mov eax,[cell]; bt rax,1Bh; cmovae`: only a bitfield read gives this (a union
  cell with `unsigned long long : 27; bShadow : 1`); the tile type is read as the cell's low int (movsxd from memory).
- The grid writes go through 0x1402B8940 (store); the roof vector grows with 0x1402A4270, relinks pNext (+0x30 of
  0x48-byte tiles) up to TileGrid+0x18 - 1 and clears the last one's (index nSize - 1).
- The shadow tile is 0x1402B1EA0(room, 13, flags) then 0x1402B25F0(version, room, nullptr, x, y, flags, that).
- The x index comes out right only as `i + nBaseX` with nBaseX in a one-member struct; the event fields are stored
  in the order record, subst group, room.
