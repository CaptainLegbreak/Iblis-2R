#include "D2Assert.h"
// Modern x64 pointer traversal retains separate row-product and column pointer offsets (no narrowed int sum); Recursive physical mask is32 bits, narrowed only by real cell operation.
// Complete primary recursive bounding-box collision operation, Collisn657/680 with full cell-range loop499/523 inlined. Positively anchored by exact Set/ResetSize callers.
struct Grid{int x,y,width,height;char gap[0x10];unsigned short*cells;};struct Room{char gap[0x38];Grid*grid;};struct Box{int left,bottom,right,top;};
Room*COLLISION_GetRoomBySubTileCoordinates(Room*,int,int); // 0x0000000140255D60
// iblis: differs compatible physical Room prefix, same field38 collision-grid as all exact collision callers.
int sub_0000000140263440(Room*,Box*,Box*); // 0x0000000140263440
inline Grid*GetGrid(Room*room){D2_ASSERT(room);return room->grid;}
// Actual D2MOO D2Collision.cpp1169 cell-range Set kernel mask is uint16_t; recursive entry retains full32 physical mask.
__forceinline void Apply(Grid*pCollisionGrid,Box*pBoundingBox,unsigned short nMask){
    const int nEndY = pBoundingBox->top - pCollisionGrid->y;
    const int nBeginY = pBoundingBox->bottom - pCollisionGrid->y;
    const int nEndX = pBoundingBox->right - pCollisionGrid->x;
    const int nBeginX = pBoundingBox->left - pCollisionGrid->x;
    int nSkip = pCollisionGrid->width;
    unsigned short* pLine = pCollisionGrid->cells + nBeginY * nSkip + nBeginX;
    nSkip -= nEndX - nBeginX + 1;

    for (int y = nBeginY; y <= nEndY; ++y)
    {
        for (int x = nBeginX; x <= nEndX; ++x)
        {
            *pLine |= nMask;
            ++pLine;
        }

        pLine += nSkip;
    }
}
void sub_00000001402638A0(Room*,Box*,int); // 0x00000001402638A0
// 0x00000001402638A0
void sub_00000001402638A0(Room*pRoom,Box*pBoundingBox,int nMask){
    pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, pBoundingBox->left, pBoundingBox->bottom);
    if (pRoom)
    {
        if (Grid* pCollisionGrid = GetGrid(pRoom))
        {
            Box pBoundingBoxes[3];
            int nBoundingBoxes = sub_0000000140263440(pRoom, pBoundingBox, pBoundingBoxes);
            if (nBoundingBoxes > 0)
            {
                Apply(pCollisionGrid, &pBoundingBoxes[0], nMask);

                for (int i = 1; i < nBoundingBoxes; ++i)
                {
                    sub_00000001402638A0(pRoom, &pBoundingBoxes[i], nMask);
                }
            }
        }
    }
}

