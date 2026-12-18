// 0x0000000140553250  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo026_ChainLightning (1.14d 0x005CA1B0, SkillSor.cpp). D2R asserts the
// missile id is in range, then checks it again; the count is narrowed in an inlined getter (as 0x1401B89A0 does).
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
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_00000001404333F0(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nX, int nY, int nOffsetX, int nOffsetY, int a11);   // 0x00000001404333F0
void sub_00000001403BD8A0(D2UnitStrc* pMissile, int nStep);   // 0x00000001403BD8A0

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

// 0x0000000140553250
int sub_0000000140553250(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
#line 1058 "D2Game\\src\\Skills\\SkillSor.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < GetMissilesTxtCount(pGame->nDataSet));
    if (nMissileId < 0 || nMissileId >= GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    const int nParam = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc, nSkillId, nSkillLevel);
    D2UnitStrc* pMissile = sub_00000001404333F0(pGame, nMissileId, pUnit, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0, 0, 0, 0, 0);
    if (!pMissile)
    {
        return 0;
    }

    sub_00000001403BD8A0(pMissile, nParam);
    return 1;
}
