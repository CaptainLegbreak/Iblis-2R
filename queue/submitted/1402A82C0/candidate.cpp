// Makes a new maze room beside another one: sized as the level's maze says, linked both ways and put in front of the level's
// rooms. Gives nothing when it does not fit there.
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
struct Node_1402808F0;
struct D2DrlgMazeStrc
{
    char _unk00[0x10];
    int nSizeX;                             // 0x10
    int nSizeY;                             // 0x14
};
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
    char _unk00[8];
    int nRooms;                             // 0x08
    char _unk0C[4];
    D2DrlgRoomStrc* pFirstRoomEx;                       // 0x10
    D2DrlgMazeStrc* pOutdoors;              // 0x18, the maze record in a maze level
    char _unk20[0xC];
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

// Its body is here because the original knew that it leaves the new room where the caller put it.
// 0x00000001402A7B70
static __declspec(noinline) int sub_00000001402A7B70(D2DrlgRoomStrc* pRoom, D2DrlgRoomStrc* pSource, int nDirection)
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

D2DrlgRoomStrc* sub_00000001402803D0(D2DrlgLevelStrc* pLevel, int nType);   // 0x00000001402803D0
void sub_0000000140280610(D2DrlgRoomStrc* pRoom);   // 0x0000000140280610
// iblis: differs the room goes by its usual name here
void sub_00000001402808F0(Node_1402808F0** ppHead, char* pOwner, int nValue);   // 0x00000001402808F0
void sub_00000001402A8110(D2DrlgRoomStrc* pDrlgRoom);   // 0x00000001402A8110
// iblis: differs the room goes by its usual name here

// Links two rooms with each other; seen from the other room the direction is the opposite one.
inline void LinkRooms(D2DrlgRoomStrc* pRoom1, D2DrlgRoomStrc* pRoom2, int nDirection)
{
    sub_00000001402808F0((Node_1402808F0**)&pRoom1->pOrth, (char*)pRoom2, nDirection);
    sub_00000001402808F0((Node_1402808F0**)&pRoom2->pOrth, (char*)pRoom1, (nDirection - 2) & 3);
}

// 0x00000001402A82C0
D2DrlgRoomStrc* sub_00000001402A82C0(D2DrlgRoomStrc* pSource, int nDirection, int bMerge)
{
    D2DrlgRoomStrc* pRoom = sub_00000001402803D0(pSource->pLevel, 2);
    D2DrlgMazeStrc* pMaze = pRoom->pLevel->pOutdoors;
    pRoom->pDrlgCoord.nWidth = pMaze->nSizeX;
    pRoom->pDrlgCoord.nHeight = pMaze->nSizeY;
    if (!sub_00000001402A7B70(pRoom, pSource, nDirection))
    {
        sub_0000000140280610(pRoom);
        return nullptr;
    }
    LinkRooms(pSource, pRoom, nDirection);
    if (bMerge)
        sub_00000001402A8110(pRoom);
    D2DrlgLevelStrc* pLevel = pSource->pLevel;
    pRoom->pDrlgRoomNext = pLevel->pFirstRoomEx;
    ++pLevel->nRooms;
    pLevel->pFirstRoomEx = pRoom;
    return pRoom;
}
