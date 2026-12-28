struct CollisionGrid_140263330
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
    char _unk0x10[0x10];
    unsigned short* pMask;                  // 0x20
};
struct D2ActiveRoomStrc
{
    char _unk0x00[0x38];
    CollisionGrid_140263330* pCollisionGrid;   // 0x38
};

D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
unsigned short sub_0000000140263330(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x0000000140263330

// Which edges of its grid a subtile lies on: 1 left, 2 top, 4 right, 8 bottom.
__forceinline int COLLISION_GetGridEdges(const CollisionGrid_140263330* pGrid, int nX, int nY)
{
    int nEdges = 0;
    if (pGrid->nSubtileX >= nX)
        nEdges = 1;
    if (pGrid->nSubtileY >= nY)
        nEdges += 2;
    if (pGrid->nSubtileX + pGrid->nWidth <= nX + 1)
        nEdges += 4;
    if (pGrid->nSubtileY + pGrid->nHeight <= nY + 1)
        nEdges += 8;
    return nEdges;
}

// Whether a unit shaped like a plus sign would collide at a subtile. On an edge of the room's grid the arm that leaves the
// grid is looked up in the neighbouring room.
// 0x0000000140263DA0
int sub_0000000140263DA0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask)
{
    D2ActiveRoomStrc* pFound = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (!pFound)
        return 1;
    CollisionGrid_140263330* pGrid = pFound->pCollisionGrid;
    if (!pGrid || !pGrid->pMask)
        return 1;
    const int nEdges = COLLISION_GetGridEdges(pGrid, nX, nY);
    const unsigned short* pMask = pGrid->pMask + (nY - pGrid->nSubtileY) * pGrid->nWidth + (nX - pGrid->nSubtileX);
    int nResult;
    switch (nEdges)
    {
    case 0:
        nResult = (unsigned short)(pMask[0] & nMask)
            || (unsigned short)(pMask[-1] & nMask)
            || (unsigned short)(pMask[1] & nMask)
            || (unsigned short)(pMask[-pGrid->nWidth] & nMask)
            || (unsigned short)(pMask[pGrid->nWidth] & nMask);
        break;
    case 1:
        nResult = (unsigned short)(pMask[0] & nMask)
            || (unsigned short)(pMask[1] & nMask)
            || (unsigned short)(pMask[-pGrid->nWidth] & nMask)
            || (unsigned short)(pMask[pGrid->nWidth] & nMask)
            || sub_0000000140263330(pFound, nX - 1, nY, nMask);
        break;
    case 2:
        nResult = (unsigned short)(pMask[0] & nMask)
            || (unsigned short)(pMask[-1] & nMask)
            || (unsigned short)(pMask[1] & nMask)
            || (unsigned short)(pMask[pGrid->nWidth] & nMask)
            || sub_0000000140263330(pFound, nX, nY - 1, nMask);
        break;
    case 3:
        nResult = (unsigned short)(pMask[0] & nMask)
            || (unsigned short)(pMask[1] & nMask)
            || (unsigned short)(pMask[pGrid->nWidth] & nMask)
            || sub_0000000140263330(pFound, nX, nY - 1, nMask)
            || sub_0000000140263330(pFound, nX - 1, nY, nMask);
        break;
    case 4:
        nResult = (unsigned short)(pMask[0] & nMask)
            || (unsigned short)(pMask[-1] & nMask)
            || (unsigned short)(pMask[-pGrid->nWidth] & nMask)
            || (unsigned short)(pMask[pGrid->nWidth] & nMask)
            || sub_0000000140263330(pFound, nX + 1, nY, nMask);
        break;
    case 6:
        nResult = (unsigned short)(pMask[0] & nMask)
            || (unsigned short)(pMask[-1] & nMask)
            || (unsigned short)(pMask[pGrid->nWidth] & nMask)
            || sub_0000000140263330(pFound, nX + 1, nY, nMask)
            || sub_0000000140263330(pFound, nX, nY - 1, nMask);
        break;
    case 8:
        nResult = (unsigned short)(pMask[0] & nMask)
            || (unsigned short)(pMask[-1] & nMask)
            || (unsigned short)(pMask[1] & nMask)
            || (unsigned short)(pMask[-pGrid->nWidth] & nMask)
            || sub_0000000140263330(pFound, nX, nY + 1, nMask);
        break;
    case 9:
        nResult = (unsigned short)(pMask[0] & nMask)
            || (unsigned short)(pMask[1] & nMask)
            || (unsigned short)(pMask[-pGrid->nWidth] & nMask)
            || sub_0000000140263330(pFound, nX - 1, nY, nMask)
            || sub_0000000140263330(pFound, nX, nY + 1, nMask);
        break;
    case 12:
        nResult = (unsigned short)(pMask[0] & nMask)
            || (unsigned short)(pMask[-1] & nMask)
            || (unsigned short)(pMask[-pGrid->nWidth] & nMask)
            || sub_0000000140263330(pFound, nX + 1, nY, nMask)
            || sub_0000000140263330(pFound, nX, nY + 1, nMask);
        break;
    default:
        nResult = 1;
        break;
    }
    return nResult;
}
