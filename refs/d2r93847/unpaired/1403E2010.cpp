#include "D2Assert.h"
struct D2DrlgTileRegion;
struct D2DrlgTileGrid { unsigned char pad0[0x18]; D2DrlgTileRegion** pCells; int* pRowOffsets; };
struct D2DrlgRoomLogicStrc { unsigned char nFlags; unsigned char pad1[0x2F]; D2DrlgTileGrid tGrid; D2DrlgTileRegion* pRegion; };
struct D2DrlgRoomStrc { unsigned char pad0[0x60]; int nTileX; int nTileY; unsigned char pad68[0x40]; D2DrlgRoomLogicStrc* pLogic; };
D2DrlgTileRegion* sub_00000001403FA790(D2DrlgTileGrid*, int, int); // 0x00000001403FA790
// 0x00000001403E2010
D2DrlgTileRegion* sub_00000001403E2010(D2DrlgRoomStrc* pRoom, int nX, int nY)
{
    D2DrlgRoomLogicStrc* pLogic = pRoom->pLogic;
#line 722 "D2Common\\src\\Drlg\\DrlgLogic.cpp"
    D2_ASSERT(pLogic);
    if (pLogic->nFlags & 1)
        return pLogic->pRegion;
    nX -= pRoom->nTileX;
    nY -= pRoom->nTileY;
    return sub_00000001403FA790(&pLogic->tGrid, nX, nY);
}
