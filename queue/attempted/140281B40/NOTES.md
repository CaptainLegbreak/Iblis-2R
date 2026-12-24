
## 2r-8hpw (claude), 2026-12-21 12:32:31Z

# 0x140281B40

Unit search around a position: (nVersion byte, room, nX, nY, callback, pArg, nSize 1..3, nMask). For each room in the
room's neighbourhood list (ppRoomList at 0, nNumRooms at +0x40), take its coords (+0x80, 16 bytes, zero for a null
room), skip it when nX/nY are more than 2 outside, then walk its units (pUnitFirst +0xA8, pRoomNext +0x160): the mask
bit per type (player >>7 and not mode 0/0x11, monster >>8 and not mode 0/0xC, object >>10, missile >>6, item >>9),
cached size X (the verified UNITS_GetUnitSizeX cache at +0x178), clamped to 3, then a 9-case jump table on
3*nSize + nUnitSize - 4 (exact, cross/diamond radius 1 and 2, box radius 1 and 2, a 2x1 cross) and the callback.

What already matches: the whole unit walk, mask switch, size cache, jump table (3*nSize hoisted in a local before
the loop), every compare case, the min written as `size < 3 ? size : 3`.

What does not:
- The coords: the original has `if (!pRoom)` zero (xorps + movups) as the fallthrough and the copy in the else, and
  then reads each int from the stack slot. Our `if (pRoom) copy else memset` gives the dword reads but the blocks in
  the other order and movdqu for the zero; flipping the if makes our compiler read the struct as two qwords.
  Member-wise zero or copy is worse.
- The original restores with `lea r11,[rsp+0x40] ... mov rsp,r11` and keeps i/ppRooms in r15/r14 with 3*nSize in
  r12; ours permutes those three. The r11 epilogue suggests the coords local stays address-taken in the original.
