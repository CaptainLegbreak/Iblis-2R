// 0x0000000140454B00  (D2R)
// Adapted from Iblis-Codex MISSMODE_SrvDo19_RadamentDeath (1.14d 0x005B0940). D2R reads the missile's position
// through the inlined client getters.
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
int MISSILE_GetFramesLeft(const D2UnitStrc* pMissile);   // 0x00000001403BB1E0
int sub_00000001404648A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillLevel, int nUnused);   // 0x00000001404648A0
int sub_0000000140464870(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillLevel, int nUnused);   // 0x0000000140464870
void sub_00000001404348F0(D2GameStrc* pGame, int nFlags, int nX, int nY, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, void* pfCallback);   // 0x00000001404348F0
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

// 0x0000000140454B00
int sub_0000000140454B00(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    const int nCurrentFrame = MISSILE_GetFramesLeft(pMissile);
    if (nCurrentFrame > 1 && nCurrentFrame < 25)
    {
        sub_00000001404348F0(pGame, 0x3002, UNITS_GetClientX(pMissile), UNITS_GetClientY(pMissile), pMissile, 124, 1, (void*)sub_00000001404648A0);
    }
    else if (nCurrentFrame == 1)
    {
        sub_00000001404348F0(pGame, 0x3002, UNITS_GetClientX(pMissile), UNITS_GetClientY(pMissile), pMissile, 124, 1, (void*)sub_0000000140464870);
    }

    return sub_0000000140463100(pGame, pMissile);
}
