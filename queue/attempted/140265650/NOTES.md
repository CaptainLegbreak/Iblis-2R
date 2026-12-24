
## 2r-8hpw (claude), 2026-12-19 21:46:53

# 0x140265650: COLLISION_RayTrace

This is the 1.14d COLLISION_RayTrace (Iblis-Codex Source/D2Common/COLLISN/Collisn.cpp, 0x0064E260), not paired
in names.csv yet. candidate.cpp is the Codex body with the D2R layout: room collision grid at room+0x38 (subtile
width at +0x08, mask at +0x20), room subtile coords at room+0x80..0x8C, COLLISION_GetRoomBySubTileCoordinates
is 0x140255D60. It compiles to 1473 bytes against 1505, with the same blocks and loops.

Found:
- The mask address must be written as pointer arithmetic,
  pGrid->pCollisionMask + (nY - nRoomY) * pGrid->nSubtileWidth + (nX - nRoomX); the array index form folds the
  two terms into one 32-bit sum and drops a movsxd/cdqe pair at every site.

Left (register allocation and spill slots):
- The original loads begin X, begin Y, end X, end Y in that order and computes delta X first; ours loads the Y
  values first.
- The original spills nEndX to rcx's home slot ([rsp+0x70]) and nEndY to rdx's ([rsp+0x78]); ours swaps them,
  and so does nEndX += nXDir (the original adds in memory, ours goes through esi).
- A few lea operand orders ([r14+r11] against [r11+r14]) after the calls and alignment nops.
Tried: swapping the nEndX/nEndY declarations, C++17, nRoomEndX = width + x.
