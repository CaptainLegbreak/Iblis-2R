// 0x0000000140458060  (D2R)
// Adapted from Iblis-Codex MISSMODE_SrvDo03_PoisonCloud_Blizzard_ThunderStorm_HandOfGod (1.14d 0x005AE480). D2R
// reads the path through an accessor (0x14034AE80).
#include "D2Assert.h"

struct D2GameStrc;
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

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

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int sub_0000000140341D30(D2DynamicPathStrc* pPath);   // 0x0000000140341D30
void sub_0000000140363C70(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x0000000140363C70
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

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

// 0x0000000140458060
int sub_0000000140458060(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    D2DynamicPathStrc* pPath = sub_000000014034AE80(pMissile);
    if (pPath && sub_0000000140341D30(pPath))
    {
        return sub_0000000140463100(pGame, pMissile);
    }

    const int nY = UNITS_GetClientY(pMissile);
    const int nX = UNITS_GetClientX(pMissile);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pMissile);
    sub_0000000140363C70(pRoom, nX, nY, 0x40);
    return sub_0000000140463100(pGame, pMissile);
}
