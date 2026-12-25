// Marks every light that hangs on a unit in another room but reaches into the given room (tested at its four extremes)
// for an update.
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct DynamicPath_140089B50
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x18];
    D2ActiveRoomStrc* pRoom;                // 0x20
};
struct StaticPath_140089B50
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    char unk0x08[0x8];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct Unit
{
    int type;                               // 0x00
    char unk0x04[0x34];
    DynamicPath_140089B50* pDynamicPath;    // 0x38: a static path for objects, items and tiles
};
struct Light_140087830
{
    int nUnitType;                          // 0x00
    int nUnitId;                            // 0x04
    bool b08;                               // 0x08
    int n0C;                                // 0x0C
    char unk0x10[0x8];
    int nRadius;                            // 0x18
    char unk0x1C[0xC];
    Light_140087830* pNext;                 // 0x28
    int n30;                                // 0x30
};
extern Light_140087830* g_0000000141DD23D0;   // 0x0000000141DD23D0
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
extern UnitHashTable_140067470 g_0000000141DD0B10[];   // 0x0000000141DD0B10
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* GetUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
// The second set of tables, which holds the units that the client makes for itself.
inline Unit* GetOtherUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType + 6], nUnitId & 0x7F, nUnitId, nUnitType);
}
D2ActiveRoomStrc* sub_0000000140255D60(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60

static __forceinline D2ActiveRoomStrc* UNITS_GetRoom(Unit* pUnit)
{
    switch (pUnit->type)
    {
    case 2:
    case 4:
    case 5:
        return ((StaticPath_140089B50*)pUnit->pDynamicPath)->pRoom;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->pRoom;
        return nullptr;
    }
}
static __forceinline int UNITS_GetXPosition(Unit* pUnit)
{
    switch (pUnit->type)
    {
    case 2:
    case 4:
    case 5:
        return ((StaticPath_140089B50*)pUnit->pDynamicPath)->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}
static __forceinline int UNITS_GetYPosition(Unit* pUnit)
{
    switch (pUnit->type)
    {
    case 2:
    case 4:
    case 5:
        return ((StaticPath_140089B50*)pUnit->pDynamicPath)->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}
static __forceinline Unit* GetUnit(Light_140087830* pLight)
{
    if (pLight->nUnitType == 6)
        return nullptr;
    if (pLight->b08)
        return sub_0000000140067470(&g_0000000141DD0B10[pLight->nUnitType], pLight->nUnitId & 0x7F, pLight->nUnitId, pLight->nUnitType);
    return GetUnit_140067470(pLight->nUnitId, pLight->nUnitType);
}

inline bool Reaches(D2ActiveRoomStrc* pUnitRoom, int nX, int nY, int nRadius, D2ActiveRoomStrc* pRoom)
{
    return sub_0000000140255D60(pUnitRoom, nX + nRadius, nY) == pRoom
        || sub_0000000140255D60(pUnitRoom, nX - nRadius, nY) == pRoom
        || sub_0000000140255D60(pUnitRoom, nX, nY + nRadius) == pRoom
        || sub_0000000140255D60(pUnitRoom, nX, nY - nRadius) == pRoom;
}

// 0x0000000140089B50
void sub_0000000140089B50(D2ActiveRoomStrc* pRoom)
{
    for (Light_140087830* pLight = g_0000000141DD23D0; pLight; pLight = pLight->pNext)
    {
        if (pLight->n0C != 2)
            continue;
        Unit* pUnit = GetUnit(pLight);
        D2_ASSERT(pUnit);
        D2ActiveRoomStrc* pUnitRoom = UNITS_GetRoom(pUnit);
        if (pUnitRoom == pRoom)
            continue;
        const int nX = UNITS_GetXPosition(pUnit);
        const int nY = UNITS_GetYPosition(pUnit);
        const int nRadius = pLight->nRadius >> 3;
        if (Reaches(pUnitRoom, nX, nY, nRadius, pRoom))
            pLight->n30 = 0;
    }
}
