// 0x000000014055B410  Source/D2Game/Skills/SkillNec.cpp
// Adapted from Iblis-Codex SKILLS_EventFunc22_AbsorbPhysicalDamage (1.14d, Source/D2Game/SKILLS/SkillNec.cpp) and
// D2MOO (MIT): Bone Armor's absorb. Takes physical damage out of the aura's remaining amount, refreshes the
// overlay when the remaining share moves by 5 percent, and ends the state when nothing is left.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x74];
    short n74;                                       // +0x74  (wAuraStat[0] in Iblis-Codex; the verified tree's name)
    short wAuraStat1;                                // +0x76
    char _unk0x78[0x28];
    short nAuraSourceState;                          // +0xA0
};

struct D2DamageStrc
{
    char _unk0x00[0x18];
    int nTickCount;                                  // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001402141A0(unsigned char nDataSet);   // 0x00000001402141A0
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int sub_00000001402141E0(unsigned char nDataSet);   // 0x00000001402141E0
int STATLIST_GetStatValue(unsigned char nDataFlag, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer);   // 0x00000001402F5DF0
void STATLIST_SetStatIfListIsValid(unsigned char nDataSet, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7C00
// iblis: differs this caller passes the data set first (movzx ecx, byte [game+0x106]) and a 16-bit layer on the stack
void sub_00000001403355A0(D2UnitStrc*, int, int);   // 0x00000001403355A0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
int sub_00000001402F7920_Forward(D2UnitStrc* pUnit, void* pArg);   // 0x00000001402F7920
void sub_00000001402F4180(unsigned char nDataFlag, D2StatListStrc* pStatList);   // 0x00000001402F4180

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

// 0x000000014055B410
int SKILLS_EventFunc22_AbsorbPhysicalDamage(D2GameStrc* pGame, int nEvent, D2UnitStrc* pAttacker, D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
#line 2861 "D2Game\\src\\Skills\\SkillNec.cpp"
    D2_ASSERT(pAttacker);
    if (!pAttacker)
    {
        return 0;
    }

#line 2866 "D2Game\\src\\Skills\\SkillNec.cpp"
    D2_ASSERT(pDamage);
    if (!pDamage)
    {
        return 0;
    }

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

#line 2881 "D2Game\\src\\Skills\\SkillNec.cpp"
    D2_ASSERT(pSkillsTxtRecord->nAuraSourceState >= 0 && pSkillsTxtRecord->nAuraSourceState < sub_00000001402141A0(pGame->nDataSet));
    if (pSkillsTxtRecord->nAuraSourceState < 0 || pSkillsTxtRecord->nAuraSourceState >= sub_00000001402141A0(pGame->nDataSet))
    {
        return 0;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pAttacker, pSkillsTxtRecord->nAuraSourceState);
    if (!pStatList)
    {
        return 0;
    }

    const int nStat1 = pSkillsTxtRecord->wAuraStat1;
    if (nStat1 < 0 || nStat1 >= sub_00000001402141E0(pGame->nDataSet))
    {
        return 0;
    }

    const int nValue1 = STATLIST_GetStatValue(pGame->nDataSet, pStatList, nStat1, 0);
    if (nValue1 <= 0)
    {
        return 0;
    }

    const int nStat0 = pSkillsTxtRecord->n74;
    if (nStat0 < 0 || nStat0 >= sub_00000001402141E0(pGame->nDataSet))
    {
        return 0;
    }

    int nValue0 = STATLIST_GetStatValue(pGame->nDataSet, pStatList, nStat0, 0);
    if (nValue0 > 0)
    {
        if (nValue0 <= pDamage->nTickCount)
        {
            pDamage->nTickCount -= nValue0;
            nValue0 = 0;
        }
        else
        {
            nValue0 -= pDamage->nTickCount;
            pDamage->nTickCount = 0;
        }

        STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, nStat0, nValue0, 0);
    }

    if (nValue0)
    {
        const int nOldParam = STATLIST_GetStatValue(pGame->nDataSet, pStatList, 84, 0);
        const int nParam = DATATBLS_ApplyRatio(nValue0, 100, nValue1);
        int nDiff = nParam - nOldParam;
        nDiff = nDiff < 0 ? -nDiff : nDiff;
        if (nDiff >= 5)
        {
            sub_00000001403355A0(pAttacker, pSkillsTxtRecord->nAuraSourceState, 1);
            STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, 84, nParam, 0);
        }
    }
    else
    {
        STATES_ToggleState(pAttacker, pSkillsTxtRecord->nAuraSourceState, 0);
        sub_00000001402F7920_Forward(pAttacker, pStatList);
        sub_00000001402F4180(pGame->nDataSet, pStatList);
    }

    return 1;
}
