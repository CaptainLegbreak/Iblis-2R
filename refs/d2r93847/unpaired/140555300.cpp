// 0x0000000140555300  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvSt11_Inferno_ArcticBlast (1.14d 0x005C8FA0, SkillSor.cpp). D2R checks the
// mana only for players, asserts the missile id is in range, then checks it again; the count is narrowed in an inlined getter (as 0x1401B89A0 does).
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
    char _unk0x6A[0x224 - 0x6A];
    short wStartMana;                                // +0x224
};

struct D2DataTables
{
    char _unk0x000[0x1128];
    unsigned __int64 nMissileRecords;                // +0x1128
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int sub_0000000140551B00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nMissileId);   // 0x0000000140551B00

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

// 0x0000000140555300
int sub_0000000140555300(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    if (!STATES_CheckState(pUnit, 12) && UNITS_GetUnitType(pUnit) == 0 && STATLIST_UnitGetStatValue(pUnit, 8, 0) < pSkillsTxtRecord->wStartMana << 8)
    {
        return 0;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
#line 212 "D2Game\\src\\Skills\\SkillSor.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < GetMissilesTxtCount(pGame->nDataSet));
    if (nMissileId < 0 || nMissileId >= GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    return sub_0000000140551B00(pGame, pUnit, nSkillId, nSkillLevel, nMissileId);
}
