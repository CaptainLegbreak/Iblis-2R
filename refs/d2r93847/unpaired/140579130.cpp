// 0x0000000140579130  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo106_ArcaneTower (1.14d 0x005CD870, SkillMonst.cpp). D2R asserts the missile
// id is in range, then checks it again (count narrowed in an inlined getter), and passes the cast id to the ring.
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
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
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

// 0x0000000140579130
int sub_0000000140579130(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
#line 2115 "D2Game\\src\\Skills\\SkillMonst.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < GetMissilesTxtCount(pGame->nDataSet));
    if (nMissileId < 0 || nMissileId >= GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    if (!SKILLS_GetTargetUnit(pGame, pUnit))
    {
        return 0;
    }

    sub_0000000140435980(pGame, pUnit, pUnit, nMissileId, nSkillId, nSkillLevel, GetUnitCastId(pUnit), sub_00000001403C4860(pGame->nDataSet, nMissileId, nSkillLevel));
    return 1;
}
