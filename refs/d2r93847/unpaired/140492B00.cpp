#include "D2Assert.h"

struct D2GameStrc;
struct D2ActiveRoomStrc;
struct D2RoomCoordListStrc;
struct D2DynamicPathStrc;
struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nGameX;
    int nGameY;
};
struct D2UnitStrc
{
    int dwUnitType;
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
};
struct D2UnkMonCreateStrc
{
    D2GameStrc* pGame;
    D2ActiveRoomStrc* pRoom;
    D2RoomCoordListStrc* pRoomCoordList;
    int nMonsterId;
    int nAnimMode;
    int nUnitGUID;
    int nX;
    int nY;
    int nMaxSearchRings;
    short nFlags;
    void* pUnk38;
};

int PATH_GetXPosition(D2DynamicPathStrc* hPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* hPath); // 0x0000000140341A30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x000000014034B440
D2UnitStrc* sub_0000000140493CC0(D2UnkMonCreateStrc* pCreate); // 0x0000000140493CC0

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5:
        return pUnit->pStaticPath->nGameX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5:
        return pUnit->pStaticPath->nGameY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x0000000140492B00
D2UnitStrc* sub_0000000140492B00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMonsterId, int nAnimMode, int nMaxSearchRings, unsigned short nFlags)
{
    D2UnkMonCreateStrc spawn;
    spawn.nMonsterId = nMonsterId;
    spawn.nAnimMode = nAnimMode;
    spawn.pUnk38 = nullptr;
    spawn.nUnitGUID = 0;
    spawn.pRoom = UNITS_GetRoom(pUnit);
    spawn.nMaxSearchRings = nMaxSearchRings;
    spawn.nFlags = nFlags;
    spawn.pGame = pGame;
    spawn.pRoomCoordList = nullptr;
    spawn.nX = UNITS_GetClientX(pUnit);
    spawn.nY = UNITS_GetClientY(pUnit);
    return sub_0000000140493CC0(&spawn);
}

