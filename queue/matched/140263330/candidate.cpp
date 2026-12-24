struct CollisionGrid_140263330
{
    int nSubtileX;                  // 0x00
    int nSubtileY;                  // 0x04
    int nWidth;                     // 0x08
    char _unk0x0C[0x14];
    unsigned short* pMask;          // 0x20
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x38];
    CollisionGrid_140263330* pCollisionGrid;   // 0x38
};

D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60

// Collision flags at a subtile, masked; outside any room's grid every flag in 0x27 counts as set.
// 0x0000000140263330
unsigned short sub_0000000140263330(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask)
{
    unsigned short nFlags = 0x27;
    D2ActiveRoomStrc* pFound = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (pFound)
    {
        CollisionGrid_140263330* pGrid = pFound->pCollisionGrid;
        if (pGrid && pGrid->pMask)
        {
            unsigned short* pRow = pGrid->pMask + (nY - pGrid->nSubtileY) * pGrid->nWidth;
            nFlags = pRow[nX - pGrid->nSubtileX];
        }
    }
    return nFlags & nMask;
}
