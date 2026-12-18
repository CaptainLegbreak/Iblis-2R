// 0x000000014040F2A0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "spawnrand" cheat handler: the first letter of its argument picks a kind (a 0, s 1, n 2, p 3, b 4, d 5, i 6,
// w 7; any other refuses), and the player's client asks 0x140486750 for one of that kind five subtiles east of the
// player. Handler signature as the cheat table's other entries use it: (game, player, arguments).
#include "D2Assert.h"

struct D2GameStrc;
struct D2ClientStrc;
struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void* sub_0000000140486750(D2ClientStrc* pClient, int nKind, D2CoordStrc tCoord);   // 0x0000000140486750

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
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

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x000000014040F2A0
int PLRMSGCHEATS_CheatSpawnrand(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    D2CoordStrc tCoord;
    tCoord.nX = UNITS_GetXPosition(pPlayer) + 5;
    tCoord.nY = UNITS_GetYPosition(pPlayer);

    int nKind = 0;
    switch (szArgs[0])
    {
    case 'p':
        nKind = 3;
        break;

    case 's':
        nKind = 1;
        break;

    case 'n':
        nKind = 2;
        break;

    case 'b':
        nKind = 4;
        break;

    case 'd':
        nKind = 5;
        break;

    case 'i':
        nKind = 6;
        break;

    case 'w':
        nKind = 7;
        break;

    case 'a':
        break;

    default:
        return 0;
    }

    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer);
    if (!sub_0000000140486750(pClient, nKind, tCoord))
    {
        return 0;
    }

    return 1;
}
