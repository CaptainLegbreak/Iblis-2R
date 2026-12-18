// Adapted from Iblis-Codex SKILLS_SrvDo024_FireWall (1.14d, Source/D2Game/SKILLS/SkillSor.cpp) and D2MOO (MIT): two
// fire wall missiles perpendicular to the caster's line to the target, with the wall's duration from dwCalc[0].
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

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

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
    short wSrvMissileB;                              // +0x6A
    char _unk0x6C[0x124];
    unsigned int dwCalc[1];                          // +0x190
};

struct D2DataTables
{
    char _unk0x00[0x1128];
    unsigned long long nMissileRecords;              // +0x1128
};

struct D2MissileStrc
{
    unsigned int dwFlags;                            // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    D2UnitStrc* pOrigin;                             // +0x10
    D2UnitStrc* pTarget;                             // +0x18
    int nMissile;                                    // +0x20
    int nX;                                          // +0x24
    int nY;                                          // +0x28
    int nTargetX;                                    // +0x2C
    int nTargetY;                                    // +0x30
    int nGfxArg;                                     // +0x34
    int nVelocity;                                   // +0x38
    int nSkill;                                      // +0x3C
    int nSkillLevel;                                 // +0x40
    unsigned char pad0044[0x2C];
    int nInitFunc;                                   // +0x70
    int nInitArg;                                    // +0x74
    unsigned char pad0078[0x20];
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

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

typedef int (*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int UNITS_GetPathTargetX(const D2UnitStrc* pUnit);   // 0x000000014034B8F0
int UNITS_GetPathTargetY(const D2UnitStrc* pUnit);   // 0x000000014034B940
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0
int sub_0000000140434E90(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissileId);   // 0x0000000140434E90
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
int sub_0000000140555170(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140555170

// 0x0000000140553950
int SKILLS_SrvDo024_FireWall(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    unsigned char const tArg1 = pGame->nDataSet;
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(tArg1, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
#line 881 "D2Game\\src\\Skills\\SkillSor.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMissileRecords));
    if (nMissileId < 0 || nMissileId >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMissileRecords) || !sub_0000000140434E90(pGame, pUnit, nMissileId))
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    int nX = 0;
    int nY = 0;
    if (pTarget)
    {
        nX = UNITS_GetClientX(pTarget);
        nY = UNITS_GetClientY(pTarget);
    }
    else
    {
        nX = UNITS_GetPathTargetX(pUnit);
        nY = UNITS_GetPathTargetY(pUnit);
    }

    if (!nX || !nY)
    {
        return 0;
    }

    D2ActiveRoomStrc* const pRoom = UNITS_GetRoom(pUnit);
    if (sub_00000001402F0750(COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY)))
    {
        return 0;
    }

    const int nFrames = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    if (nFrames > 0)
    {
        SUNIT_IterateUnitsOfType(pGame, 3, pUnit, sub_0000000140555170);
    }

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 0x21;
    missileParams.pOwner = pUnit;
    missileParams.nX = nX;
    missileParams.nY = nY;
    missileParams.nSkill = nSkillId;
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nMissile = nMissileId;

    int nDiffX = UNITS_GetClientX(pUnit);
    nDiffX -= nX;
    int nDiffY = UNITS_GetClientY(pUnit);
    nDiffY -= nY;

    missileParams.nTargetX = nX - nDiffY;
    missileParams.nTargetY = nY + nDiffX;
    D2UnitStrc* pMissile = sub_00000001405371A0(pGame, &missileParams);
    if (pMissile)
    {
        sub_00000001403BD8A0(pMissile, nFrames);
    }

    missileParams.nTargetX = nX + nDiffY;
    missileParams.nTargetY = nY - nDiffX;
    pMissile = sub_00000001405371A0(pGame, &missileParams);
    if (pMissile)
    {
        sub_00000001403BD8A0(pMissile, nFrames);
    }

    const int nMissileB = pSkillsTxtRecord->wSrvMissileB;
    if (!(nMissileB >= 0 && nMissileB < sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet)))
        return 1;
    missileParams.nMissile = nMissileB;
    missileParams.dwFlags = 1;
    missileParams.nTargetX = 0;
    missileParams.nTargetY = 0;
    pMissile = sub_00000001405371A0(pGame, &missileParams);
    if (pMissile)
    {
        sub_00000001403BD8A0(pMissile, nFrames);
    }
    
    return 1;
}
