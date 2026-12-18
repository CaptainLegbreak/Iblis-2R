#include "D2Assert.h"

// Skill-list naming follows D2MOO (MIT); the unit member offset is D2R-specific.
struct D2SkillListStrc;

struct D2UnitStrc
{
    unsigned char pad0[0x100];
    D2SkillListStrc* pSkills;
};

// 0x000000014034B6E0
D2SkillListStrc* UNITS_GetSkillList(D2UnitStrc* pUnit)
{
#line 1377 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    return pUnit->pSkills;
}
