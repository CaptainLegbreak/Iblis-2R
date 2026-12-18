// 0x000000014055E2B0  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo063_PoisonExplosion (1.14d 0x005C5E60, SkillNec.cpp). The 1.14d `!nSkillId`
// test survives. D2R asserts the missile id is in range, then checks it again (count narrowed in an inlined getter),
// and passes the cast id to the poison cloud helper.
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
};

struct D2DataTables
{
    char _unk0x000[0x1128];
    unsigned __int64 nMissileRecords;                // +0x1128
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int sub_000000014033A4F0_IsCorpseSelectable(D2UnitStrc* pUnit, unsigned char nValue);   // 0x000000014033A4F0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void UNITROOM_RefreshUnit(D2UnitStrc* pUnit);   // 0x000000014038EBF0
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_0000000140463770(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMissile, int nSubMissile, int nSkillId, int nSkillLevel, int nCastId, int nHitPar, int nParam, int nUnused);   // 0x0000000140463770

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

// 0x000000014055E2B0
int sub_000000014055E2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!nSkillId)
    {
        return 0;
    }

#line 2471 "D2Game\\src\\Skills\\SkillNec.cpp"
    D2_ASSERT(pSkillsTxtRecord->wSrvMissileA >= 0 && pSkillsTxtRecord->wSrvMissileA < GetMissilesTxtCount(pGame->nDataSet));
    if (pSkillsTxtRecord->wSrvMissileA >= 0 && pSkillsTxtRecord->wSrvMissileA < GetMissilesTxtCount(pGame->nDataSet))
    {
        D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
        if (!pTarget || !sub_000000014033A4F0_IsCorpseSelectable(pTarget, 0))
        {
            return 0;
        }

        STATES_ToggleState(pTarget, 118, 1);
        UNITROOM_RefreshUnit(pTarget);
        sub_0000000140463770(pGame, pUnit, pTarget, pSkillsTxtRecord->wSrvMissileA, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0, 2, 0);
    }

    return 1;
}
