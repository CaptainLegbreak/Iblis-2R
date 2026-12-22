// D2Game\src\Skills\SkillBar.cpp
// D2R-only skill do (Colossal Ancients): rolls calc2 percent ("Escalation 1 Skill Success" in the roll log); on
// success casts the skill from calc5 at the level from calc1 through 0x14056B020. Then runs the Whirlwind-style do
// 0x140568F40.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2GameStrc;
struct D2SeedStrc;
struct D2SkillListStrc;
struct D2SkillStrc;
struct D2SkillsTxt;
struct D2UnitStrc;

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;                 // 0x106
};

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
    char unk0x02[0x192];
    int dwCalc2;                          // 0x194
    int nConsumeChargeCalc;                 // 0x198
    char unk0x19C[0x8];
    int dwCalc1A4;                          // 0x1A4
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2UnitStrc
{
    char unk0x00[0x28];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0xD0];
    D2SkillListStrc* pHolder;               // 0x100
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x28];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char unk0x48[0x4];
    int nVariant;                           // 0x4C
};

const D2SkillsTxt* sub_000000014006CD90(unsigned char nItemsTxtVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
int sub_00000001402C1610(unsigned char nItemsTxtVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610
void sub_0000000140472120(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140472120
// iblis: differs the same object under the type this unit uses
int sub_0000000140472400(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140472400
// iblis: differs the same object under the type this unit uses

inline unsigned int RollPercentage(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = pSeed->nHighSeed + 0x6ac690c5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed) % 100;
}

inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromUnitAndId(D2UnitStrc* pUnit, int nSkillId, int nVariant)
{
    D2_ASSERT(pUnit);
    D2SkillStrc* pBest = nullptr;
    if (pUnit->pHolder)
    {
        for (D2SkillStrc* pSkill = pUnit->pHolder->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
        {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nVariant == nVariant)
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGUID != -1 && pSkill->nSkillLevel > pBest->nSkillLevel)
                pBest = pSkill;
        }
        }
    }
    return pBest;
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    return &pUnit->pSeed;
}

// 0x0000000140472250
int sub_0000000140472250(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, nSkillId, 0);
    if (pSkillsTxtRecord && pSkill)
    {
        const int nChance = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->nConsumeChargeCalc, nSkillId, nSkillLevel);
        const int nRoll = RollPercentage(UNITS_GetSeed(pUnit));
        if (nRoll < nChance)
        {
            const int nFollowUpSkill = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwCalc1A4, nSkillId, nSkillLevel);
            const int nFollowUpLevel = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwCalc2, nSkillId, nSkillLevel);
            sub_0000000140472120(pGame, pUnit, nFollowUpSkill, nFollowUpLevel);
        }
    }

    return sub_0000000140472400(pGame, pUnit, nSkillId, nSkillLevel);
}
