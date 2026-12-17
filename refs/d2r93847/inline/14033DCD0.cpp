// 0x000000014033DCD0  D2Common\src\Skills\Skills.cpp
// From Iblis-Codex's SKILLS_GetSkillById (1.14d 0x006439B0); D2R reads the list through UNITS_GetSkillList.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2SkillsTxt
{
    short nSkillId;
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;
    D2SkillStrc* pNextSkill;
    char unk0x10[0x3C];
    int nOwnerGUID;
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;
};

D2SkillListStrc* UNITS_GetSkillList(D2UnitStrc* pUnit);   // 0x000000014034B6E0

// 0x000000014033DCD0
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    D2SkillListStrc* pSkillList = UNITS_GetSkillList(pUnit);
#line 578 "D2Common\\src\\Skills\\Skills.cpp"
    D2_ASSERT(pSkillList);
    if (!pSkillList)
        return nullptr;

    for (D2SkillStrc* pSkill = pSkillList->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
    }
    return nullptr;
}
