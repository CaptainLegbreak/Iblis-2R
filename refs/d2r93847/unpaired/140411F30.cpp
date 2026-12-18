// 0x0000000140411F30  Source/D2Game/Player/PlrMsgCheats.cpp
// The cheat table's "shrine" entry (D2R-only): kills (0x14044DB20, the player as the killer) the live monster that
// 0x1403B28D0 finds around the player's position (filter 0x140418F40); refused when there is none. The position is
// read through CmnAccess.h's inline accessors (assert line 1706). Handler signature as the cheat table's other
// entries use it: (game, player, arguments).
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

typedef int (*UNITFINDFILTER)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2UnitStrc* sub_00000001403B28D0(unsigned char nDataSet, D2UnitStrc* pUnit, int nX, int nY, int nArg, UNITFINDFILTER pfFilter);   // 0x00000001403B28D0
int sub_0000000140418F40(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140418F40
void sub_000000014044DB20_KillUnit(D2GameStrc* pGame, D2UnitStrc* pVictim, D2UnitStrc* pKiller, int nFlag);   // 0x000000014044DB20

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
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
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x0000000140411F30
int PLRMSGCHEATS_CheatShrine(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nX = UNITS_GetClientX(pPlayer);
    D2UnitStrc* pMonster = sub_00000001403B28D0(pGame->nDataSet, pPlayer, nX, UNITS_GetClientY(pPlayer), 0, sub_0000000140418F40);
    if (!pMonster)
    {
        return 0;
    }

    sub_000000014044DB20_KillUnit(pGame, pMonster, pPlayer, 1);
    return 1;
}
