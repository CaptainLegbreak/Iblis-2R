// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    D2CoordStrc tCoord;                     // 0x10
};

struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x3C];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x2C];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int frame;                              // 0x170
};

struct D2TxtRecord_000000014029C050
{
    char unk0x00[0x98];
    int dwFrameCnt[8];                      // 0x98
};
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char nVersion, unsigned int nClassId);   // 0x000000014029C050
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
void sub_000000014036AF70(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom);   // 0x000000014036AF70
D2UnitStrc* AllocUnit(int nUnitType, int nClassId, int nX, int nY, D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, unsigned short nArg7, int nMode, int nArg9, void* pArg10);   // 0x00000001403767C0
// iblis: differs the same object, seen through the types this unit names

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tCoord;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pCoord->nY = pUnit->pDynamicPath->wPosY;
            pCoord->nX = pUnit->pDynamicPath->wPosX;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}

// Opens the last portal of the act next to the unit, once, in the level it belongs to.
// 0x000000014038FAE0
int ACT5Q6_UnitIterate_CreateLastPortal(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom || pRoom->data->pLevel->nLevelId != 132)
        return 0;
    D2CoordStrc tCoord;
    UNITS_GetCoords(pUnit, &tCoord);
    tCoord.nX += 5;
    D2ActiveRoomStrc* pFreeRoom = UNITS_GetRoom(pUnit);
    sub_000000014036AF70(pGame, pRoom, &tCoord, 5, 0x1C09, &pFreeRoom);
    if (pFreeRoom)
    {
        D2UnitStrc* pPortal = AllocUnit(2, 565, tCoord.nX, tCoord.nY, pGame, pFreeRoom, 1, 1, 0, nullptr);
        if (pPortal)
        {
            const D2TxtRecord_000000014029C050* pObjectsTxtRecord = sub_000000014029C050(pGame->nItemsTxtVersion, pPortal->dwClassId);
            Event(pGame, pPortal, 1, pGame->frame + 1 + (static_cast<unsigned int>(pObjectsTxtRecord->dwFrameCnt[1]) >> 8), nullptr, 0, 0, 0);
        }
    }
    return 1;
}
