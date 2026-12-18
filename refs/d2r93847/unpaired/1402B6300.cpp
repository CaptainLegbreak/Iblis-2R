// 0x00000001402B6300  D2Client\src\Skills\SkillsWar.cpp
// D2R-only (Warlock). Client side of a skill that fires the missile 0x1402B35F0 picks for it: the missile must be a
// row of Missiles.txt (count through Fog's NarrowCast); its damage is the missile's level value plus the skill's
// calc at +0x190, with the calc at +0x194 as a second value. Hands them to 0x140215690.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2SkillsTxt
{
    unsigned char pad0000[0x190];
    int dwCalc190;                                     // +0x190
    int dwCalc194;                                     // +0x194
};

struct D2DataTablesStrc
{
    unsigned char pad0000[0x1128];
    unsigned long long nMissilesTxtRecordCount;        // +0x1128
};

unsigned char UNITS_GetDataSet(D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
int sub_00000001402B35F0_GetMissile(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001402B35F0
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
void sub_000000014034E790_SetUnitFlag40(D2UnitStrc* pUnit, int bOn);   // 0x000000014034E790
int sub_00000001403C4860(unsigned char nDataFlag, int nMissileId, int nSkillLevel);   // 0x00000001403C4860
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
void sub_0000000140215690(D2UnitStrc* pUnit, D2UnitStrc* pSource, int nValue, int nMissile, int nSkillId, int nSkillLevel, int nCastId, int nDamage);   // 0x0000000140215690

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001402B6300
int sub_00000001402B6300_FireMissile(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxt)
    {
        return 0;
    }

    const int nMissile = sub_00000001402B35F0_GetMissile(pUnit, nSkillId);
    if (nMissile < 0 || nMissile >= NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nMissilesTxtRecordCount))
    {
        return 0;
    }

    sub_000000014034E790_SetUnitFlag40(pUnit, 1);
    int nDamage = sub_00000001403C4860(nDataSet, nMissile, nSkillLevel);
    nDamage += sub_00000001403B5160(nDataSet, pUnit, pSkillsTxt->dwCalc190, nSkillId, nSkillLevel);
    const int nValue = sub_00000001403B5160(nDataSet, pUnit, pSkillsTxt->dwCalc194, nSkillId, nSkillLevel);
    sub_0000000140215690(pUnit, pUnit, nValue, nMissile, nSkillId, nSkillLevel, GetUnitCastId(pUnit), nDamage);
    return 1;
}
