struct D2CollisionGrid;
struct D2DrlgCoordsStrc
{
    int nSubtileX;                  // 0x00
    int nSubtileY;                  // 0x04
    int nSubtileWidth;              // 0x08
    int nSubtileHeight;             // 0x0C
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppAdjacent;  // 0x00
    char pad08[0x30];
    D2CollisionGrid* pCollisionGrid;    // 0x38
    unsigned nRooms;                // 0x40
    char pad44[0x3C];
    D2DrlgCoordsStrc tCoords;       // 0x80
};
struct D2CoordStrc
{
    int nX;
    int nY;
};
struct D2BoundingBoxStrc
{
    int nLeft;
    int nBottom;
    int nRight;
    int nTop;
};

D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0
unsigned short sub_00000001402AB2B0(D2ActiveRoomStrc* pRoom, D2BoundingBoxStrc* pBox, unsigned nMask);   // 0x00000001402AB2B0

inline unsigned short COLLISION_CheckMaskWithSize(D2ActiveRoomStrc* pRoom, int nX, int nY, int nSize, int nMask)
{
    if (nSize <= 1)
        return sub_00000001402AB0A0(pRoom, nX, nY, nMask);

    int nHalf = (unsigned int)nSize >> 1;
    D2BoundingBoxStrc tBox;
    tBox.nLeft = nX - nHalf;
    tBox.nBottom = nY - nHalf;
    tBox.nRight = tBox.nLeft - 1 + nSize;
    tBox.nTop = nSize - 1 + tBox.nBottom;
    return sub_00000001402AB2B0(pRoom, &tBox, nMask);
}

// Searches outward from *pCoord, in growing squares on a two-subtile grid, for a spot free of nMask; leaves the spot
// in *pCoord and its room in *ppRoom, or null when nothing is free within 49 subtiles.
// 0x00000001402AD9B0
void sub_00000001402AD9B0(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nUnitSize, int nMask, D2ActiveRoomStrc** ppRoom)
{
    D2CoordStrc tStart = *pCoord;
    D2DrlgCoordsStrc tCoords;
    if (pRoom)
        tCoords = pRoom->tCoords;
    else
        tCoords = {};

    for (int i = -1; i > -50; --i)
    {
        for (int j = i; j < -i; j += 2)
        {
            int nY = tStart.nY + j;
            pCoord->nY = nY;
            D2ActiveRoomStrc* pRowRoom = pRoom;
            if (nY < tCoords.nSubtileY || nY >= tCoords.nSubtileY + tCoords.nSubtileHeight)
                pRowRoom = sub_000000014029DA80(pRoom, pCoord->nX, nY);
            if (!pRowRoom)
                continue;

            for (int k = i; k < -i; k += 2)
            {
                int nX = tStart.nX + k;
                tCoords = pRowRoom->tCoords;
                pCoord->nX = nX;
                D2ActiveRoomStrc* pFound = pRowRoom;
                if (nX < tCoords.nSubtileX || nX >= tCoords.nSubtileX + tCoords.nSubtileWidth)
                    pFound = sub_000000014029DA80(pRowRoom, nX, pCoord->nY);
                if (pFound && !COLLISION_CheckMaskWithSize(pFound, pCoord->nX, pCoord->nY, nUnitSize + 2, nMask))
                {
                    *ppRoom = pFound;
                    return;
                }
            }
        }
    }
    *ppRoom = 0;
}
