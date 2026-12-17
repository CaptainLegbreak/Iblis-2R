#include "D2Assert.h"
#include "D2R/Structs.h"

D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* pList); // 0x000000014033E090

// Adapted from D2MOO's classic UNITS_GetUsedSkill (MIT).
// 0x000000014034BA40
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit)
{
#line 1522 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    return SKILLS_GetUsedSkillFromSkillList(pUnit->pSkills);
}

