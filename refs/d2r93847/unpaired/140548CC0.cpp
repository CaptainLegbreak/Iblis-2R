// 0x0000000140548CC0  Source/D2Game/Quests/a5q4.cpp
// iblis: std:c++17
// Adapted from Iblis-Codex's ACT5Q4_AnyaOpenPortal (1.14d, Source/D2Game/Quests/a5q4.cpp).

#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2Act5Quest4Strc
{
    char _unk0x00[0x89];
    unsigned char bWaypointNotActivated;             // +0x89
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    D2Act5Quest4Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
unsigned char DRLG_GetActNoFromLevelId(unsigned char nDataSet, int nLevelId);
int PATH_GetXPosition(D2DynamicPathStrc* hPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* hPath);   // 0x0000000140341A30
int D2GAME_CreatePortalObject(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nDestLevel, D2UnitStrc** ppSourceUnit, int nObjectId, int bPerm, int nArg10);   // 0x0000000140432CE0

static __forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    }

    return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
}

static __forceinline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    }

    return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
}

// 0x0000000140548CC0
void ACT5Q4_AnyaOpenPortal(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 34);
    if (!pQuestData->tQuestDataEx.bWaypointNotActivated)
    {
        return;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    if (DRLG_GetActNoFromLevelId(pGame->nDataSet, nLevelId) != 4)
    {
        return;
    }

    const int nY = CLIENTS_GetUnitY(pUnit) + 5;
    if (D2GAME_CreatePortalObject(pGame, nullptr, UNITS_GetRoom(pUnit), CLIENTS_GetUnitX(pUnit) + 10, nY, 121, nullptr, 60, 1, 0))
    {
        pQuestData->tQuestDataEx.bWaypointNotActivated = 0;
    }
}
