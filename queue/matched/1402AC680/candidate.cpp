struct CollisionGrid_1402AB0A0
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
    CollisionGrid_1402AB0A0* pCollisionGrid;   // 0x38
};

struct Rect_1402AC680
{
    int nLeft;      // 0x00
    int nTop;       // 0x04
    int nRight;     // 0x08
    int nBottom;    // 0x0C

    Rect_1402AC680() {}
};

D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void sub_00000001402AB420(D2ActiveRoomStrc* pRoom, Rect_1402AC680* pRect, int nMask);   // 0x00000001402AB420
void sub_00000001402AC920(D2ActiveRoomStrc*room,int x,int y,unsigned mask);   // 0x00000001402AC920

// Clears collision flags around a subtile in the given pattern: 1 is the subtile alone, 2 is handed to the
// pattern helper, 3 is the 3x3 block around it.
// 0x00000001402AC680
void sub_00000001402AC680(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask)
{
    if (!pRoom)
        return;

    switch (nPattern)
    {
    case 0:
        return;
    case 1:
    {
        D2ActiveRoomStrc* pFound = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
        if (pFound)
        {
            CollisionGrid_1402AB0A0* pGrid = pFound->pCollisionGrid;
            if (pGrid && pGrid->pMask)
            {
                const long long nIndex = static_cast<long long>(nX - pGrid->nSubtileX) + (nY - pGrid->nSubtileY) * pGrid->nWidth;
                pGrid->pMask[nIndex] &= ~nMask;
            }
        }
        break;
    }
    case 2:
        sub_00000001402AC920(pRoom, nX, nY, nMask);
        break;
    case 3:
    {
        Rect_1402AC680 tRect;
        tRect.nLeft = nX - 1;
        tRect.nRight = nX + 1;
        tRect.nTop = nY - 1;
        tRect.nBottom = nY + 1;
        sub_00000001402AB420(pRoom, &tRect, nMask);
        break;
    }
    }
}
