// 0x0000000140575320  Source/D2Game/Skills/SkillDruid.cpp
// Adapted from Iblis-Codex SKILLS_EventFunc25_AbsorbElementalDamage (1.14d, Source/D2Game/SKILLS/SkillDruid.cpp)
// and D2MOO (MIT), after its verified sibling 0x14055B410: Cyclone Armor's absorb. Takes fire, cold and lightning
// damage out of the aura's remaining amount, refreshes the overlay when the remaining share rises by 5 percent, and
// ends the state when nothing is left.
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
    char _unk0x00[0x20];
    int dwFireDamage;                                // +0x20
    char _unk0x24[0x8];
    int dwLtngDamage;                                // +0x2C
    char _unk0x30[0x4];
    int dwColdDamage;                                // +0x34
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
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / static_cast<long long>(nDivisor));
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

static __forceinline int SKILLS_SubtractAbsorbedDamage(int* pDamage, int nAbsorb)
{
    const int nDamage = *pDamage;
    *pDamage = nAbsorb <= nDamage ? nDamage - nAbsorb : 0;
    return nAbsorb <= nDamage ? 0 : nAbsorb - nDamage;
}

// 0x0000000140575320
int SKILLS_EventFunc25_AbsorbElementalDamage(D2GameStrc* pGame, int nEvent, D2UnitStrc* pAttacker, D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
#line 1422 "D2Game\\src\\Skills\\SkillDruid.cpp"
    D2_ASSERT(pAttacker);
    if (!pAttacker)
    {
        return 0;
    }

#line 1427 "D2Game\\src\\Skills\\SkillDruid.cpp"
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

#line 1442 "D2Game\\src\\Skills\\SkillDruid.cpp"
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
    if (nValue0)
    {
        if (pDamage->dwFireDamage > 0)
        {
            int nNewDamage;
            int nLeft;
            if (nValue0 <= pDamage->dwFireDamage)
            {
                nLeft = 0;
                nNewDamage = pDamage->dwFireDamage - nValue0;
            }
            else
            {
                nLeft = nValue0 - pDamage->dwFireDamage;
                nNewDamage = 0;
            }

            pDamage->dwFireDamage = nNewDamage;
            nValue0 = nLeft;
        }

        if (pDamage->dwColdDamage > 0)
        {
            nValue0 = SKILLS_SubtractAbsorbedDamage(&pDamage->dwColdDamage, nValue0);
        }

        if (pDamage->dwLtngDamage > 0)
        {
            nValue0 = SKILLS_SubtractAbsorbedDamage(&pDamage->dwLtngDamage, nValue0);
        }

        STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, nStat0, nValue0, 0);
    }

    if (nValue0 > 0)
    {
        const int nOldParam = STATLIST_GetStatValue(pGame->nDataSet, pStatList, 84, 0);
        const int nParam = DATATBLS_ApplyRatio(nValue0, 100, nValue1);
        if (nParam - nOldParam >= 5)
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
