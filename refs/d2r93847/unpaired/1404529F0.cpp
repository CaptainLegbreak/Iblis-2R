// 0x00000001404529F0  (D2R)
// Adapted from Iblis-Codex MISSMODE_SrvHit54_BaalSpawnMonsters (1.14d 0x005ACAF0). D2R's preset spawn takes a
// flags word after the mode.
#include "D2Assert.h"

struct D2GameStrc;
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2SkillStrc
{
    char _unk0x00[0x2C];
    int nParam3;                                     // +0x2C
};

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
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nFlags);   // 0x000000014033DD40
D2UnitStrc* D2GAME_SpawnPresetMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nClassId, int nX, int nY, int nMode, short nFlags);   // 0x000000014050A050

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

// 0x00000001404529F0
int sub_00000001404529F0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        return 1;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        return 1;
    }

    const int nSkillId = sub_00000001403BC450(pMissile);
    D2SkillStrc* pSkill = sub_000000014033DD40_GetSkill(pOwner, nSkillId, 0);
    if (!pSkill)
    {
        return 1;
    }

    const int nMonsterId = pSkill->nParam3;
    const int nY = UNITS_GetClientY(pMissile);
    const int nX = UNITS_GetClientX(pMissile);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pMissile);
    D2GAME_SpawnPresetMonster(pGame, pRoom, nMonsterId, nX, nY, 1, 0);
    return 1;
}
