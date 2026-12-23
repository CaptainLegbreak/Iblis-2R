
## 2r-l38k (claude), 2026-12-23 22:20:27Z

# 0x1402EAF30 DRLGPRESET_BuildArea (D2R form of Codex 1.14d 0x00667ED0), 972 B

candidate.cpp (970 bytes) has the image's instructions in the image's order through the whole function; what
differs is the frame: our grid and its spill slots sit 0x20 bytes higher (grid at rsp+0x78, image's at 0x58,
the image keeps the cell value, the registered room and the two grid pointers at 0x80..0x98 above it), and two
registers swap in the single-room branch (rbx/rdi). It still carries climb.py's non-original helpers
(volatile accesses, one-member wrapper structs); clean.cpp is the same source without them (925 bytes).

What the D2R form needs (all in both files):
- Signature (version byte, pLevel, pDrlgMap, 64-bit nFlags, bool bSingleRoom); AllocRoomEx 0x1402C98B0 takes
  (pLevel, 2) with no version; the registry append (0x14028B4C0 then 0x1402EBC90 with a local copy of the room)
  follows every AddRoomExToLevel.
- `__declspec(noalias)` on 0x1402EA720 (the preset area builder that fills the grid): the image keeps the grid's
  rows and cells pointers in r10/r11 across the room calls, so the link knew it keeps no pointer to the grid.
- Fill writes the row offsets into the local array itself (`rows[i]`), not through `g->rows`.
- The maze grid flag set is `pMazeGrid->header.height |= 1` (+0xC, Codex's "nHeight"); the preset room's flags
  at +0x10 are 64-bit (qword stores of 0 and 1); pMazeGrid at +0x1D0.
