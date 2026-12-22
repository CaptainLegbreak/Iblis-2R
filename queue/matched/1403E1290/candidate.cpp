#include "D2Assert.h"

struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; };

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2StaticPathStrc
{
    void* pRoom;                                       // +0x00
    int nTargetX;                                      // +0x08
    int nTargetY;                                      // +0x0C
    D2CoordStrc tGameCoords;                           // +0x10
};

struct D2UnitStrc
{
    int dwUnitType;                                    // +0x00
    int dwClassId;                                     // +0x04
    unsigned char pad0008[0x38 - 0x08];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
    unsigned char pad0040[0x124 - 0x40];
    unsigned int dwFlagEx;                              // +0x124
};

struct D2GameStrc
{
    char pad0000[0x106];
    unsigned char nItemsTxtVersion;                          // +0x106
};

struct Event_1403E1290
{
    void* pReserved;                                   // +0x00
    D2UnitStrc* pUnit;                                 // +0x08
};

inline int PATH_GetXPosition(D2DynamicPathStrc* hPath) { return hPath->wPosX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* hPath) { return hPath->wPosY; }

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetXPosition(pUnit->pDynamicPath);
        return 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetYPosition(pUnit->pDynamicPath);
        return 0;
    }
}

struct D2ActiveRoomStrc;
struct Record_14006CAE0;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
void sub_00000001403E0E50(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pReserved, Event_1403E1290* pEvent);   // 0x00000001403E0E50

// Passes the event's unit on to 0x1403E0E50 when it is not flagged 0x20000 and its cell is free of collision mask 0x801.
// 0x00000001403E1290
void sub_00000001403E1290(D2GameStrc* pGame, Event_1403E1290* pEvent)
{
    D2UnitStrc* pUnit = pEvent->pUnit;
    D2_ASSERT(pUnit);
    if (pUnit->dwFlagEx & 0x20000)
        return;
    D2_ASSERT(pUnit->dwClassId != 0x158);
    const int nY = UNITS_GetYPosition(pUnit);
    const int nX = UNITS_GetXPosition(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (sub_00000001402AB0A0(pRoom, nX, nY, 0x801))
        return;
    D2_ASSERT(UNITS_GetRoom(pUnit));
    D2_ASSERT(sub_000000014006CAE0(pGame->nItemsTxtVersion, (short)pUnit->dwClassId));
    sub_00000001403E0E50(pGame, pUnit, nullptr, pEvent);
}
