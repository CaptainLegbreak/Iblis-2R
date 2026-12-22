#include "D2Assert.h"
struct D2SkillStrc;
struct D2SkillListStrc;
struct D2UnitStrc
{
    char pad00[0x100];
    D2SkillListStrc* pSkills;               // +0x100
};
D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* pList);   // 0x000000014033E090
// 93847: 0x000000014034BA40 (no function here; every other marker is this build's)
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return SKILLS_GetUsedSkillFromSkillList(pUnit->pSkills);
}
