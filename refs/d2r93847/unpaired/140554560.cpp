// 0x0000000140554560  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo028_Meteor_Blizzard_Eruption_BaalTaunt_Catapult (1.14d 0x005CA3E0, SkillSor.cpp).
// D2R asserts the missile id is in range, then checks it again (count narrowed in an inlined getter), passes the cast
// id to the missile, and flags missile 546's unit (+0x1B4).
#include "D2Assert.h"

struct D2UnitStrc
{
    char _unk0x000[0x1B4];
    unsigned char bUnk0x1B4;                         // +0x1B4
};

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
int sub_0000000140434E90(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissileId);   // 0x0000000140434E90
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_0000000140433700(D2GameStrc* pGame, D2UnitStrc* pOwner, int nSkillId, int nSkillLevel, int nCastId, int nMissile, int nX, int nY);   // 0x0000000140433700
// iblis: differs this caller tests the created missile (rax) the function returns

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

// 0x0000000140554560
int sub_0000000140554560(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
#line 1170 "D2Game\\src\\Skills\\SkillSor.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < GetMissilesTxtCount(pGame->nDataSet));
    if (nMissileId < 0 || nMissileId >= GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    if (!sub_0000000140434E90(pGame, pUnit, nMissileId))
    {
        return 0;
    }

    D2UnitStrc* pMissile = sub_0000000140433700(pGame, pUnit, nSkillId, nSkillLevel, GetUnitCastId(pUnit), nMissileId, 0, 0);
    if (!pMissile)
    {
        return 0;
    }

    if (nMissileId == 546)
    {
        pMissile->bUnk0x1B4 = 1;
    }

    return 1;
}
