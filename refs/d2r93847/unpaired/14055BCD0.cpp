// 0x000000014055BCD0  Source/D2Game/Skills/SkillNec.cpp
// Adapted from Iblis-Codex SKILLS_EventFunc05_LifeTap (1.14d, Source/D2Game/SKILLS/SkillNec.cpp) and D2MOO (MIT): a
// unit under Life Tap that deals physical damage heals the unit for a percent of it (the
// curse's caster's formula), and plays the skill's overlay.
#include "D2Assert.h"

#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))

struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0xA2];
    short wAuraTargetState;                          // +0xA2
    char _unk0xA4[0xBE];
    short wOverlay162;                               // +0x162
    char _unk0x164[0x2C];
    unsigned int dwCalc[4];                          // +0x190
};

struct D2DamageStrc
{
    char _unk0x00[0x18];
    int nTickCount;                                  // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001402141A0(unsigned char nDataSet);   // 0x00000001402141A0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int sub_00000001402F6E20(D2StatListStrc* pStatList);   // 0x00000001402F6E20
int sub_00000001402F6E30(D2StatListStrc* pStatList);   // 0x00000001402F6E30
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4D20
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
int sub_0000000140214160(unsigned char nTableSet);   // 0x0000000140214160
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay, int nLayer);   // 0x0000000140349020

static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }

    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

// 0x000000014055BCD0
int SKILLS_EventFunc05_LifeTap(D2GameStrc* pGame, int nEvent, D2UnitStrc* pAttacker, D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
    if (!pAttacker || !pUnit)
    {
        return 0;
    }

    if (UNITS_GetUnitType(pAttacker) != 0 && UNITS_GetUnitType(pAttacker) != 1)
    {
        return 0;
    }

    if ((UNITS_GetUnitType(pUnit) != 0 && UNITS_GetUnitType(pUnit) != 1) || sub_000000014034C2C0(pUnit) || !pDamage || pDamage->nTickCount <= 0)
    {
        return 0;
    }

    int nLevel = nSkillLevel;
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

#line 2805 "D2Game\\src\\Skills\\SkillNec.cpp"
    D2_ASSERT(nSkillLevel > 0);
    if (nSkillLevel < 0)
    {
        nLevel = 1;
    }

    if (pSkillsTxtRecord->wAuraTargetState < 0 || pSkillsTxtRecord->wAuraTargetState >= sub_00000001402141A0(pGame->nDataSet) || !STATES_CheckState(pAttacker, pSkillsTxtRecord->wAuraTargetState))
    {
        return 0;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pAttacker, pSkillsTxtRecord->wAuraTargetState);
    if (!pStatList)
    {
        return 0;
    }

    const int nOwnerGUID = sub_00000001402F6E20(pStatList);
    const int nOwnerType = sub_00000001402F6E30(pStatList);
    D2UnitStrc* pOwner = SUNIT_GetServerUnit(pGame, nOwnerType, nOwnerGUID);
    const int nPercent = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwCalc[0], nSkillId, nLevel);
    const int nLifeGain = DATATBLS_ApplyRatio(pDamage->nTickCount, nPercent, 100);
    int nLife = STATLIST_UnitGetStatValue(pUnit, 6, 0);
    const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit);
    if (nLife <= 0 || nMaxLife <= 0)
    {
        return 0;
    }

    nLife += nLifeGain;
    nLife = D2_MIN(nLife < 1 ? 1 : nLife, nMaxLife);
    STATLIST_SetUnitStat(pUnit, 6, nLife, 0);
    if (pSkillsTxtRecord->wOverlay162 > 0 && pSkillsTxtRecord->wOverlay162 < sub_0000000140214160(pGame->nDataSet))
    {
        UNITS_SetOverlay(pUnit, pSkillsTxtRecord->wOverlay162, 0);
    }

    return 1;
}
