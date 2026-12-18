// 0x00000001405734C0  Source/D2Game/Skills/SkillAss.cpp
// iblis: std:c++17
// Iblis-Codex SKILLS_ApplyProgressiveDamageBonus: a progressive charge-up's stat list adds its charges times the
// skill's first calc to the damage's elemental percentage and shows the skill's target overlay. Adapted from
// Iblis-Codex; D2R asserts the stat range and takes the data set from the unit.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;
struct D2SkillStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x74];
    short n74;                                       // +0x74
    char _unk0x76[0xE8];
    short wTgtOverlay;                               // +0x15E
    char _unk0x160[0x30];
    int dwCalc[2];                                   // +0x190
};

struct D2DamageStrc
{
    char _unk0x00[0x1C];
    int dwEnDmgPct;                                  // +0x1C
};

struct D2DataTables
{
    char _unk0x00[0x1230];
    unsigned long long nOverlayRecords;       // +0x1230
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int STATLIST_GetStatValue(unsigned char nDataFlag, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer);   // 0x00000001402F5DF0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc*, int, int);   // 0x000000014033DD40
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue, int nUnused);   // 0x000000014033D1E0
// iblis: differs this caller passes the third argument as a full int (lea r8d, [rbp + 1]), not a byte
int sub_00000001402141E0(unsigned char nDataSet);   // 0x00000001402141E0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay, int nLayer);   // 0x0000000140349020

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001405734C0
void SKILLS_ApplyProgressiveDamageBonus(D2GameStrc* pGame, D2UnitStrc* pUnit, D2StatListStrc* pStatList, D2DamageStrc* pDamage)
{
    const int nSkillId = STATLIST_GetStatValue(UNITS_GetDataSet(pUnit), pStatList, 350, 0);
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return;
    }

    int nSkillLevel = STATLIST_GetStatValue(UNITS_GetDataSet(pUnit), pStatList, 351, 0);
    const int nMaxLevel = sub_000000014033D1E0_GetSkillLevel(pUnit, sub_000000014033DD40_GetSkill(pUnit, nSkillId, 0), 1, 0);
    if (nMaxLevel > nSkillLevel)
    {
        nSkillLevel = nMaxLevel;
    }

    if (nSkillLevel <= 0)
    {
        return;
    }

#line 344 "D2Game\\src\\Skills\\SkillAss.cpp"
    D2_ASSERT(pSkillsTxtRecord->n74 >= 0 && pSkillsTxtRecord->n74 < sub_00000001402141E0(nDataSet));
    if (pSkillsTxtRecord->n74 < 0 || pSkillsTxtRecord->n74 >= sub_00000001402141E0(nDataSet))
    {
        return;
    }

    const int nCharges = STATLIST_GetStatValue(nDataSet, pStatList, pSkillsTxtRecord->n74, 0);
    if (nCharges <= 0)
    {
        return;
    }

    pDamage->dwEnDmgPct += nCharges * sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(SUNIT_GetGameFromUnit(pUnit), pUnit);
    if (pTarget && pSkillsTxtRecord->wTgtOverlay > 0 && pSkillsTxtRecord->wTgtOverlay < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nOverlayRecords))
    {
        UNITS_SetOverlay(pTarget, pSkillsTxtRecord->wTgtOverlay, 0);
    }
}
