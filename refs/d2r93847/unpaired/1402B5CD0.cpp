// 0x00000001402B5CD0  D2Client\src\Skills\SkillsWar.cpp
// D2R-only (Warlock). Client side of a skill that fires the missile 0x1402B35F0 picks from the unit toward the skill's
// target point, with the skill's two calcs (+0x190, +0x194) as the missile's damage values; a positive second calc
// sets flag 4 and +0x38. D2MissileStrc as in the verified 0x140522CD0; the unit position is CmnAccess.h's accessor.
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
    unsigned char pad0044[0x68 - 0x44];
    int nCastId;                                       // +0x68
    unsigned char pad006C[0x98 - 0x6C];
};

struct D2SkillsTxt
{
    unsigned char pad0000[0x190];
    int dwCalc190;                                     // +0x190
    int dwCalc194;                                     // +0x194
};

struct D2DataTables
{
    unsigned char pad0000[0x1128];
    unsigned long long nMissileRecords;        // +0x1128
};

struct D2MissileWaveArgs
{
    int nArg0;                                         // +0x00
    unsigned int nArg1;                                // +0x04
    int nArg2;                                         // +0x08
    int nArg3;                                         // +0x0C
    int nArg4;                                         // +0x10
    int _unk0x14;                                      // +0x14
    int _unk0x18;                                      // +0x18
    int _unk0x1C;                                      // +0x1C

    // non-original: the empty constructor keeps the record out of the /GS buffer area (frame slot as the original)
    D2MissileWaveArgs() {}
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2UnitStrc* sub_00000001401B7760_CreateMissile(D2MissileStrc* pParams, int nUnused);   // 0x00000001401B7760
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bOn);   // 0x000000014034E790
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
int sub_00000001402B35F0_GetMissile(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001402B35F0
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
int sub_0000000140214C80_GetSkillTargetPoint(D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140214C80
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
void sub_00000001403BF600(D2UnitStrc* pMissile, const D2MissileWaveArgs* pArgs);   // 0x00000001403BF600

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001402B5CD0
int sub_00000001402B5CD0_Cast(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    UNITS_SetUnitFlag40(pUnit, 1);
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxt)
    {
        return 0;
    }

    const int nMissile = sub_00000001402B35F0_GetMissile(pUnit, nSkillId);
    if (nMissile < 0 || nMissile >= NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nMissileRecords))
    {
        return 0;
    }

    int nTargetX;
    int nTargetY;
    if (!sub_0000000140214C80_GetSkillTargetPoint(pUnit, &nTargetX, &nTargetY))
    {
        return 0;
    }

    const int nValue1 = sub_00000001403B5160(nDataSet, pUnit, pSkillsTxt->dwCalc190, nSkillId, nSkillLevel);
    const int nValue2 = sub_00000001403B5160(nDataSet, pUnit, pSkillsTxt->dwCalc194, nSkillId, nSkillLevel);

#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);

    int nX;
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        nX = pUnit->pStaticPath->nX;
        break;
    default:
        nX = pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
        break;
    }

    int nY;
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        nY = pUnit->pStaticPath->nY;
        break;
    default:
        nY = pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
        break;
    }

    D2MissileStrc tParams{};
    tParams.dwFlags = 0x21;
    tParams.pOwner = pUnit;
    tParams.nX = nX;
    tParams.nY = nY;
    tParams.nTargetX = nTargetX;
    tParams.nTargetY = nTargetY;
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nMissile = nMissile;
    tParams.nCastId = GetUnitCastId(pUnit);
    if (nValue2 > 0)
    {
        tParams.dwFlags |= 4;
        tParams.nVelocity = 1;
    }

    D2UnitStrc* pMissile = sub_00000001401B7760_CreateMissile(&tParams, 0);
    if (pMissile)
    {
        D2MissileWaveArgs tDamage;
        tDamage.nArg3 = 0;
        tDamage.nArg4 = 0;
        tDamage.nArg0 = 0;
        tDamage.nArg1 = nValue1;
        tDamage.nArg2 = nValue2;
        sub_00000001403BF600(pMissile, &tDamage);
    }

    return 1;
}
