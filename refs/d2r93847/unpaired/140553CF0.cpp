// 0x0000000140553CF0  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo022_NovaAttack (1.14d 0x005C9B50, SkillSor.cpp). D2R asserts the missile id
// is in range, then checks it again; the count is narrowed in an inlined getter (as 0x1401B89A0 does).
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    int dwCalc;                                      // +0x190
};

struct D2DataTables
{
    char _unk0x000[0x1128];
    unsigned __int64 nMissileRecords;                // +0x1128
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140571700
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int sub_00000001403C4860(unsigned char nDataFlag, int nMissileId, int nSkillLevel);   // 0x00000001403C4860
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_0000000140435980(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMissileId, int nSkillId, int nSkillLevel, int nCastId, int nVelocity);   // 0x0000000140435980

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

// 0x0000000140553CF0
int sub_0000000140553CF0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    UNITS_SetUnitFlag40(pUnit, 1);

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = sub_0000000140571700(pUnit, nSkillId);
#line 709 "D2Game\\src\\Skills\\SkillSor.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < GetMissilesTxtCount(pGame->nDataSet));
    if (nMissileId < 0 || nMissileId >= GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    int nVelocity = sub_00000001403C4860(pGame->nDataSet, nMissileId, nSkillLevel);
    nVelocity += sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc, nSkillId, nSkillLevel);
    sub_0000000140435980(pGame, pUnit, pUnit, nMissileId, nSkillId, nSkillLevel, GetUnitCastId(pUnit), nVelocity);
    return 1;
}
