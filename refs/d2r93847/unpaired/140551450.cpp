// Based on Iblis-Codex's SKILLS_CreateBlazeMissile (1.14d 0x005C9D90, Source/D2Game/SKILLS/SkillSor.cpp): a unit
// under Blaze leaves the skill's missile on each new subtile. D2R checks the skill id and level with asserts,
// reads the stats with the unit's data set and passes the cast id (stat 202) to the missile. Unit X/Y getters and
// the missile parameters as in verified 0x1405562B0.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
};

struct D2DynamicPathStrc;
struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    unsigned char pad0044[0x24];
    int nCastId;                                     // +0x68
    unsigned char pad006C[0x2C];
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
int sub_000000014021ED80(unsigned char nDataSet);   // 0x000000014021ED80
int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int STATLIST_GetStatValue(unsigned char nDataSet, D2StatListStrc* pList, int nStatId, unsigned short nLayer); // 0x00000001402F5DF0
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_0000000140381810(D2DynamicPathStrc* pPath);   // 0x0000000140381810
D2UnitStrc* sub_00000001405371A0(D2GameStrc* pGame, D2MissileStrc* pParams); // 0x00000001405371A0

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

// 0x0000000140551450
void SKILLS_CreateBlazeMissile(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2DynamicPathStrc* pPath = sub_000000014034AE80(pUnit);
    if (!pPath || !sub_0000000140381810(pPath))
    {
        return;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 13);
    if (!pStatList)
    {
        return;
    }

    const int nSkillId = STATLIST_GetStatValue(UNITS_GetDataSet(pUnit), pStatList, 350, 0);
    int nSkillLevel = STATLIST_GetStatValue(UNITS_GetDataSet(pUnit), pStatList, 351, 0);
    const int nCastId = STATLIST_GetStatValue(UNITS_GetDataSet(pUnit), pStatList, 202, 0);
#line 803 "D2Game\\src\\Skills\\SkillSor.cpp"
    D2_ASSERT(nSkillId > 0 && nSkillId < sub_000000014021ED80(pGame->nDataSet));
    if (nSkillId <= 0 || nSkillId >= sub_000000014021ED80(pGame->nDataSet))
    {
        return;
    }

#line 808 "D2Game\\src\\Skills\\SkillSor.cpp"
    D2_ASSERT(nSkillLevel > 0);
    if (nSkillLevel < 0)
    {
        nSkillLevel = 1;
    }

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
#line 819 "D2Game\\src\\Skills\\SkillSor.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet));
    if (nMissileId < 0 || nMissileId >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet))
    {
        return;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (DUNGEON_IsRoomInTown(pRoom))
    {
        return;
    }

    const int nX = UNITS_GetClientX(pUnit);
    const int nY = UNITS_GetClientY(pUnit);

    D2MissileStrc missileParams = {};
    missileParams.nX = nX;
    missileParams.dwFlags = 0x21;
    missileParams.pOwner = pUnit;
    missileParams.nCastId = nCastId;
    missileParams.nY = nY;
    missileParams.nSkill = nSkillId;
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nMissile = nMissileId;
    sub_00000001405371A0(pGame, &missileParams);
}
