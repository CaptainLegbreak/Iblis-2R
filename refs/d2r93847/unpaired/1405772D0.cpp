// 0x00000001405772D0  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo118_Twister_Tornado (1.14d 0x005C72F0, SkillDruid.cpp). D2R asserts the missile id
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
int sub_00000001405769F0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCount, int nMissileId, int nSkillId, int nSkillLevel, int bFlag);   // 0x00000001405769F0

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

// 0x00000001405772D0
int sub_00000001405772D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = sub_0000000140571700(pUnit, nSkillId);
#line 488 "D2Game\\src\\Skills\\SkillDruid.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < GetMissilesTxtCount(pGame->nDataSet));
    if (nMissileId < 0 || nMissileId >= GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    const int nParam = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc, nSkillId, nSkillLevel);
    if (nParam <= 0)
    {
        return 0;
    }

    return sub_00000001405769F0(pGame, pUnit, nParam, nMissileId, nSkillId, nSkillLevel, 0);
}
