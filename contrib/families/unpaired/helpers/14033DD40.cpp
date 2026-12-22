#include "D2Assert.h"
struct D2SkillsTxt
{
    short nSkillId;                         // +0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // +0x00
    D2SkillStrc* pNextSkill;                // +0x08
    char pad10[0x28];
    int nSkillLevel;                        // +0x38
    char pad3C[0x8];
    int nOwnerGUID;                         // +0x44
    char pad48[0x4];
    int nVariant;                           // +0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // +0x00
};
struct D2UnitStrc
{
    char pad00[0x100];
    D2SkillListStrc* pSkills;               // +0x100
};
// 93847: 0x000000014033DD40 (no function here; every other marker is this build's)
D2SkillStrc* SKILLS_GetHighestLevelSkillFromUnitAndId(D2UnitStrc* pUnit, int nSkillId, int nVariant)
{
    if (!pUnit || !pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pBest = nullptr;
    do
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
        pSkill = pSkill->pNextSkill;
    } while (pSkill);
    return pBest;
}
