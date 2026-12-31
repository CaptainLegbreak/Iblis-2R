// Sets a new maze room beside another one, by direction, and tells whether it fits: the level must stay within its size, and no
// neighbor of the old room and no other room may be in the way.
struct D2DrlgCoordStrc
{
    int nPosX;                              // 0x00
    int nPosY;                              // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};
struct D2DrlgRoomStrc;
struct D2DrlgOrthStrc
{
    D2DrlgRoomStrc* pRoom;                            // 0x00
    int nDirection;                         // 0x08
    int bPreset;                            // 0x0C
    int bInit;                              // 0x10
    char _pad14[4];
    D2DrlgCoordStrc* pBox;                            // 0x18
    D2DrlgOrthStrc* pNext;                            // 0x20
};
struct D2DrlgLevelStrc;
struct D2DrlgRoomStrc
{
    D2DrlgOrthStrc* pOrth;                            // 0x00
    char _unk08[0x40];
    D2DrlgRoomStrc* pDrlgRoomNext;                            // 0x48
    char _unk50[0x10];
    D2DrlgCoordStrc pDrlgCoord;                           // 0x60
    char _unk70[0x20];
    D2DrlgLevelStrc* pLevel;                          // 0x90
};
struct D2DrlgLevelStrc
{
    char _unk00[0x10];
    D2DrlgRoomStrc* pFirstRoomEx;                       // 0x10
    char _unk18[0x14];
    int nWidth;                             // 0x2C
    int nHeight;                            // 0x30
    char _unk34[0x1C4];
    int nLevelId;                           // 0x1F8
};
#define Max(a, b) ((a) > (b) ? (a) : (b))
#define Min(a, b) ((a) < (b) ? (a) : (b))

// Whether two rectangles are apart by the margin at least.
__forceinline int Separate(const D2DrlgCoordStrc* a, const D2DrlgCoordStrc* b, int nMargin)
{
    int dx;
    if (a->nPosX < b->nPosX)
        dx = b->nPosX - a->nWidth - a->nPosX;
    else
        dx = a->nPosX - b->nWidth - b->nPosX;
    int dy;
    if (a->nPosY < b->nPosY)
        dy = b->nPosY - a->nHeight - a->nPosY;
    else
        dy = a->nPosY - b->nHeight - b->nPosY;
    return dx >= nMargin || dy >= nMargin;
}

__forceinline int NotOverlap(D2DrlgLevelStrc* pLevel, D2DrlgRoomStrc* pRoom, D2DrlgRoomStrc* pIgnored, int nMargin)
{
    for (D2DrlgRoomStrc* p = pLevel->pFirstRoomEx; p; p = p->pDrlgRoomNext)
    {
        if (p != pRoom && p != pIgnored)
        {
            if (!Separate(&pRoom->pDrlgCoord, &p->pDrlgCoord, nMargin))
                return 0;
        }
    }
    return 1;
}

// Whether the level, with the new room, stays within its size. Two levels have no limit.
__forceinline int Fits(D2DrlgLevelStrc* pLevel, D2DrlgRoomStrc* pRoom)
{
    if (pLevel->nLevelId != 107 && pLevel->nLevelId != 28)
    {
        D2DrlgRoomStrc* pNode = pLevel->pFirstRoomEx;
        D2DrlgRoomStrc*& p = pNode;
        int nLeft = p->pDrlgCoord.nPosX;
        int nTop = p->pDrlgCoord.nPosY;
        int nRight = p->pDrlgCoord.nPosX + p->pDrlgCoord.nWidth;
        int nBottom = p->pDrlgCoord.nPosY + p->pDrlgCoord.nHeight;
        for (; pNode; pNode = p->pDrlgRoomNext)
        {
            nRight = Max(p->pDrlgCoord.nPosX + p->pDrlgCoord.nWidth, nRight);
            nLeft = Min(p->pDrlgCoord.nPosX, nLeft);
            nBottom = Max(p->pDrlgCoord.nPosY + p->pDrlgCoord.nHeight, nBottom);
            nTop = Min(p->pDrlgCoord.nPosY, nTop);
        }
        nLeft = Min(pRoom->pDrlgCoord.nPosX, nLeft);
        nTop = Min(pRoom->pDrlgCoord.nPosY, nTop);
        nRight = Max(pRoom->pDrlgCoord.nPosX + pRoom->pDrlgCoord.nWidth, nRight);
        nBottom = Max(pRoom->pDrlgCoord.nPosY + pRoom->pDrlgCoord.nHeight, nBottom);
        if (pLevel->nWidth < nRight - nLeft || pLevel->nHeight < nBottom - nTop)
            return 0;
    }
    return 1;
}

// 0x00000001402A7B70
int sub_00000001402A7B70(D2DrlgRoomStrc* pRoom, D2DrlgRoomStrc* pSource, int nDirection)
{
    struct Source { D2DrlgRoomStrc* pRoom; } from = { pSource };
    switch (nDirection)
    {
    case 0:
        pRoom->pDrlgCoord.nPosX = from.pRoom->pDrlgCoord.nPosX - from.pRoom->pDrlgCoord.nWidth;
        pRoom->pDrlgCoord.nPosY = from.pRoom->pDrlgCoord.nPosY;
        break;
    case 1:
        pRoom->pDrlgCoord.nPosX = from.pRoom->pDrlgCoord.nPosX;
        pRoom->pDrlgCoord.nPosY = from.pRoom->pDrlgCoord.nPosY - from.pRoom->pDrlgCoord.nHeight;
        break;
    case 2:
        pRoom->pDrlgCoord.nPosX = from.pRoom->pDrlgCoord.nPosX + from.pRoom->pDrlgCoord.nWidth;
        pRoom->pDrlgCoord.nPosY = from.pRoom->pDrlgCoord.nPosY;
        break;
    case 3:
        pRoom->pDrlgCoord.nPosX = from.pRoom->pDrlgCoord.nPosX;
        pRoom->pDrlgCoord.nPosY = from.pRoom->pDrlgCoord.nPosY + from.pRoom->pDrlgCoord.nHeight;
        break;
    case 4:
        pRoom->pDrlgCoord.nPosX = from.pRoom->pDrlgCoord.nPosX - from.pRoom->pDrlgCoord.nWidth;
        pRoom->pDrlgCoord.nPosY = from.pRoom->pDrlgCoord.nPosY - from.pRoom->pDrlgCoord.nHeight;
        break;
    case 5:
        pRoom->pDrlgCoord.nPosX = from.pRoom->pDrlgCoord.nPosX + from.pRoom->pDrlgCoord.nWidth;
        pRoom->pDrlgCoord.nPosY = from.pRoom->pDrlgCoord.nPosY - from.pRoom->pDrlgCoord.nHeight;
        break;
    case 6:
        pRoom->pDrlgCoord.nPosX = from.pRoom->pDrlgCoord.nPosX + from.pRoom->pDrlgCoord.nWidth;
        pRoom->pDrlgCoord.nPosY = from.pRoom->pDrlgCoord.nPosY + from.pRoom->pDrlgCoord.nHeight;
        break;
    case 7:
        pRoom->pDrlgCoord.nPosX = from.pRoom->pDrlgCoord.nPosX - from.pRoom->pDrlgCoord.nWidth;
        pRoom->pDrlgCoord.nPosY = from.pRoom->pDrlgCoord.nPosY + from.pRoom->pDrlgCoord.nHeight;
        break;
    }
    if (!Fits(pRoom->pLevel, pRoom))
        return 0;
    for (D2DrlgOrthStrc* p = pSource->pOrth; p; p = p->pNext)
    {
        const D2DrlgCoordStrc* const& pCoord = &pRoom->pDrlgCoord;
        const D2DrlgCoordStrc* const& pBox = p->pBox;
        if (!Separate(pCoord, pBox, 0))
            return 0;
    }
    return NotOverlap(pRoom->pLevel, pRoom, pSource, 0);
}
