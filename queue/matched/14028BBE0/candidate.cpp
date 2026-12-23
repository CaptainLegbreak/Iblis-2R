struct D2UnitStrc;

struct D2CoordStrc
{
    int nX;                              // 0x00
    int nY;                              // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

struct D2ActiveRoomStrc
{
    char unk0x00[0x80];
    D2CoordStrc tCoords;                    // 0x80
};

struct D2FP32_16
{
    unsigned short wOffset;                 // 0x00
    unsigned short wPosition;               // 0x02
};

struct D2PathPointStrc
{
    unsigned int dwPrecisionX;              // 0x00
    unsigned int dwPrecisionY;              // 0x04
};

struct D2DynamicPathStrc
{
    D2PathPointStrc nCurrent;            // 0x00
    int nTargetX;                           // 0x08
    int nTargetY;                           // 0x0C
    char unk0x10[0x20 - 0x10];
    D2ActiveRoomStrc* pRoom;                // 0x20
    D2ActiveRoomStrc* pPreviousRoom;        // 0x28
    int unk0x30;                            // 0x30
    int nUnk34;                             // 0x34
    char unk0x38[0x40 - 0x38];
    D2UnitStrc* pUnit;                      // 0x40
    unsigned int dwFlags;                   // 0x48
};

D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* p, int x, int y);   // 0x000000014029DA80
void sub_00000001402AA400(D2UnitStrc* pUnit);   // 0x00000001402AA400
void sub_00000001402AA0C0(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x00000001402AA0C0
void sub_00000001402AA2B0(D2UnitStrc* unit);   // 0x00000001402AA2B0

inline bool IsInRoom(const D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    return nX >= pRoom->tCoords.nX && nX < pRoom->tCoords.nX + pRoom->tCoords.nWidth
        && nY >= pRoom->tCoords.nY && nY < pRoom->tCoords.nY + pRoom->tCoords.nHeight;
}


// Moves a path to a point: its client position, and the room when the point is no longer in the unit's own.
// 0x000000014028BBE0
void sub_000000014028BBE0(D2DynamicPathStrc* pPath, D2PathPointStrc tPoint, D2ActiveRoomStrc* pHintRoom)
{
    if ((pPath->dwFlags & 0x40000) && !COLLISION_GetRoomBySubTileCoordinates(pPath->pRoom, tPoint.dwPrecisionX >> 16, tPoint.dwPrecisionY >> 16))
    {
        pPath->nUnk34 = 0;
        return;
    }
    pPath->nCurrent = tPoint;
    unsigned int nX = tPoint.dwPrecisionX >> 11;
    unsigned int nY = tPoint.dwPrecisionY >> 11;
    pPath->nTargetX = (int)(nX - nY) >> 1;
    pPath->nTargetY = (nY + nX) >> 2;
    if (!pPath->pUnit || !(pPath->dwFlags & 1))
        return;
    const D2PathPointStrc tNow = tPoint; int nTileX = tNow.dwPrecisionX >> 16;
    int nTileY = tNow.dwPrecisionY >> 16;
    D2ActiveRoomStrc* pRoom = pPath->pRoom;
    if (pRoom && IsInRoom(pRoom, nTileX, nTileY))
        return;
    D2ActiveRoomStrc* pNewRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nTileX, nTileY);
    if (!pNewRoom)
    {
        if (pHintRoom)
            pNewRoom = COLLISION_GetRoomBySubTileCoordinates(pHintRoom, nTileX, nTileY);
        if (!pNewRoom && (pPath->dwFlags & 0x40000))
        {
            pPath->nUnk34 = 0;
            return;
        }
    }
    D2UnitStrc* pUnit = pPath->pUnit;
    pPath->pPreviousRoom = pPath->pRoom;
    if (pPath->pRoom)
        sub_00000001402AA400(pUnit);
    pPath->dwFlags |= 2;
    pPath->pRoom = pNewRoom;
    if (pNewRoom)
    {
        sub_00000001402AA0C0(pUnit, pNewRoom);
        sub_00000001402AA2B0(pUnit);
    }
}
