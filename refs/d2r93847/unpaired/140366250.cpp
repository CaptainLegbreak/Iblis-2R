#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2CollisionGridStrc
{
    int nSubtileX;
    int nSubtileY;
    int nSubtileWidth;
    unsigned char padding[0x14];
    unsigned short* pCollisionMask;
};

D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY); // 0x000000014038DFB0
D2CollisionGridStrc* sub_00000001402EFB30(D2ActiveRoomStrc* pRoom); // 0x00000001402EFB30

// 0x0000000140366250
unsigned short COLLISION_GetNearbyMaskedCell(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask)
{
    unsigned short nCellMask = 0x27;
    D2ActiveRoomStrc* pAtRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (pAtRoom)
    {
        D2CollisionGridStrc* pGrid = sub_00000001402EFB30(pAtRoom);
#line 461 "D2Common\\src\\Collisn\\Collisn.cpp"
        D2_ASSERT(pGrid && pGrid->pCollisionMask);
        if (pGrid && pGrid->pCollisionMask)
            nCellMask = pGrid->pCollisionMask[(nY - pGrid->nSubtileY) * pGrid->nSubtileWidth + static_cast<long long>(nX - pGrid->nSubtileX)];
    }
    return nMask & nCellMask;
}
