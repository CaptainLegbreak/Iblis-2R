// 0x000000014056F610  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo054_BladeShield (1.14d 0x005D7E10, SkillAss.cpp). D2R asserts the aura state
// is in range, then checks it again; the states count is narrowed in an inlined getter.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0xA0];
    short nAuraSourceState;                          // +0xA0
};

struct D2DataTables
{
    char _unk0x000[0x298];
    unsigned long long nStates;                      // +0x298
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
struct D2SkillStrc;
struct D2ActiveRoomStrc;
D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nFlags);   // 0x000000014033DD40
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
int sub_000000014056EA10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014056EA10

template <class T, class U>
static __forceinline T NarrowCount(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue && nNarrowValue >= 0);
    return nNarrowValue;
}

static __forceinline int GetStatesTxtCount(unsigned char nDataSet)
{
    return NarrowCount<int>(DATATBLS_GetDataTables(nDataSet)->nStates);
}

// 0x000000014056F610
int sub_000000014056F610(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

#line 3178 "D2Game\\src\\Skills\\SkillAss.cpp"
    D2_ASSERT(pSkillsTxtRecord->nAuraSourceState >= 0 && pSkillsTxtRecord->nAuraSourceState < GetStatesTxtCount(pGame->nDataSet));
    if (pSkillsTxtRecord->nAuraSourceState < 0 || pSkillsTxtRecord->nAuraSourceState >= GetStatesTxtCount(pGame->nDataSet) || !sub_000000014033DD40_GetSkill(pUnit, nSkillId, 0))
    {
        return 0;
    }

    if (!sub_00000001402F0750(UNITS_GetRoom(pUnit)))
    {
        sub_000000014056EA10(pGame, pUnit, nSkillId, nSkillLevel);
    }

    return 1;
}
