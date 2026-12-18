// 0x000000014033EF10 Source/D2Common/Skills/Skills.cpp
// Adapted from the D2MOO (MIT) right-active-skill traversal; layouts are x64.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillsTxt;

struct D2SkillStrc
{
    const D2SkillsTxt* pSkillsTxt;
    D2SkillStrc* pNextSkill;
    unsigned char pad0010[0x3c];
    int nOwnerGUID;
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;
    D2SkillStrc* pLeftSkill;
    D2SkillStrc* pRightSkill;
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nTableSet, int nSkillId); // 0x0000000140097790
D2SkillStrc* UNITS_GetStartSkill(D2UnitStrc* pUnit); // 0x000000014034B720
D2SkillListStrc* UNITS_GetSkillList(D2UnitStrc* pUnit); // 0x000000014034B6E0

// 0x000000014033EF10
void SKILLS_SetRightActiveSkill(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(UNITS_GetDataSet(pUnit), nSkillId);
#line 1426 "D2Common\\src\\Skills\\Skills.cpp"
    D2_ASSERT(pSkillsTxt);

    D2SkillStrc* pSkill = UNITS_GetStartSkill(pUnit);
    int bSkillFound = 0;
    while (pSkill && !bSkillFound)
    {
        if (pSkill->pSkillsTxt != pSkillsTxt || pSkill->nOwnerGUID != nOwnerGUID)
            pSkill = pSkill->pNextSkill;
        else
            bSkillFound = 1;
    }
    if (bSkillFound)
        UNITS_GetSkillList(pUnit)->pRightSkill = pSkill;
}