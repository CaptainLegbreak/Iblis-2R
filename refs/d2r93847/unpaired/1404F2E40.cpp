// 0x00000001404F2E40  Source/D2Game/Player/PlrMsg.cpp
// Adapted from Iblis-Codex's D2GAME_PlayerChangeAct (1.14d, Source/D2Game/Player/PlrMsg.cpp).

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

unsigned char DRLG_GetActNoFromLevelId(unsigned char nDataSet, int nLevelId);
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
int DUNGEON_GetTownLevelIdFromActNo(unsigned char nDataSet, unsigned char nAct);   // 0x00000001402EF990
int PATH_GetXPosition(D2DynamicPathStrc* hPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* hPath);   // 0x0000000140341A30
int D2GAME_CreatePortalObject(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nDestLevel, D2UnitStrc** ppSourceUnit, int nObjectId, int bPerm, int nArg10);   // 0x0000000140432CE0
void LEVEL_WarpUnit(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nDestinationLevelId, int nTileCalc);   // 0x0000000140488180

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

// 0x00000001404F2E40
void D2GAME_PlayerChangeAct(D2GameStrc* pGame, D2UnitStrc* pUnit, int dwDestLvl, int nTileCalc)
{
    const unsigned char nDestAct = DRLG_GetActNoFromLevelId(pGame->nDataSet, dwDestLvl);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    const unsigned char nSourceAct = DRLG_GetActNoFromLevelId(pGame->nDataSet, DUNGEON_GetLevelIdFromRoom(pRoom));

    if (!dwDestLvl)
    {
        const int nTownLevelId = DUNGEON_GetTownLevelIdFromActNo(pGame->nDataSet, nSourceAct);
        LEVEL_WarpUnit(pGame, pUnit, nTownLevelId, nTileCalc);
        return;
    }

    if (nDestAct == nSourceAct)
    {
        const int nX = CLIENTS_GetUnitX(pUnit) - 5;
        const int nY = CLIENTS_GetUnitY(pUnit);
        D2GAME_CreatePortalObject(pGame, pUnit, pRoom, nX, nY, dwDestLvl, nullptr, 59, 0, 0);
    }
    else
    {
        LEVEL_WarpUnit(pGame, pUnit, dwDestLvl, nTileCalc);
    }
}
