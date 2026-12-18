// 0x00000001405874A0  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo130_VineAttack (1.14d 0x005D1CD0). D2R narrows the missiles record count
// (Fog NarrowCast.h) in an inlined count getter (as 0x1401B89A0 does) and sets unit flag 0x40 through its setter.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
    char _unk0x6A[0x190 - 0x6A];
    int dwCalc;                                      // +0x190
};

struct D2DataTables
{
    char _unk0x000[0x1128];
    unsigned __int64 nMissileRecords;                // +0x1128
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void sub_0000000140587F90(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissile, int nCount, int nSkillId, int nSkillLevel);   // 0x0000000140587F90

template <class T, class U>
static __forceinline T NarrowCount(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue && nNarrowValue >= 0);
    return nNarrowValue;
}

static __forceinline int GetMissilesTxtCount(unsigned char nDataSet)
{
    return NarrowCount<int>(DATATBLS_GetDataTables(nDataSet)->nMissileRecords);
}

// 0x00000001405874A0
int sub_00000001405874A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissile = pSkillsTxtRecord->wSrvMissileA;
    if (nMissile <= 0 || nMissile >= GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    const int nCount = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc, nSkillId, nSkillLevel);
    if (nCount <= 0)
    {
        return 0;
    }

    sub_0000000140587F90(pGame, pUnit, nMissile, nCount, nSkillId, nSkillLevel);
    return 1;
}
