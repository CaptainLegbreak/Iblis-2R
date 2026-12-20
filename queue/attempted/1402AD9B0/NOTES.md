
## 2r-8hpw (claude), 2026-12-20 01:13:47

# 0x1402AD9B0: spiral search for a free spot (collision mask), result room through an out pointer

Shape is understood (see best.cpp): args (pRoom, D2CoordStrc* pCoord, nUnitSize, nMask, D2ActiveRoomStrc** ppRoom).
Rings i = -1 down to -49; rows j = i, i+2, .. < -i (pCoord->nY = start.y + j, room looked up when y leaves the
cached room box); columns k likewise (pCoord->nX = start.x + k, room box re-copied from the row room each column);
test is COLLISION_CheckMaskWithSize(found, x, y, nUnitSize + 2, nMask) (<=1: 0x1402AB0A0 point test, else a box of
size centred on the spot through 0x1402AB2B0). First free spot: *ppRoom = room, return; none: *ppRoom = 0.

Needed: D2BoundingBoxStrc with a user constructor (otherwise /GS adds a cookie); `if (!pRoom) zero else copy` order.

Left: register allocation. The original keeps tStart in memory ([rsp+0x38], reads y from +0x3c), keeps nMask in r13,
spills nUnitSize and pRoom to their home slots and ppRoom to [rsp+0x30], and forms x + i as (x - y) + (y + i).
Ours keeps x in a register and forms y + i as (y - x) + (x + i), spills nMask instead. Also the coords box is stored
with movdqa (ours) vs movups (original). Tried coordinates as loop induction variables (worse), taking tStart's
address (worse).
