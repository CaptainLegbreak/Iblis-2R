// 0x000000014033D1E0  SKILLS_GetSkillLevel (Iblis-Codex D2Common Skills.cpp, 1.14d 0x006442A0 region)
// D2R asserts the unit, passes a byte on to the bonus level and reads the max level from the unit's data set.
// D2RLoader replaced the entry with a jump to D2RCore's ReadWideSkillLevel; the prologue is restored.
// iblis: std:c++17
#include "D2Assert.h"

#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))

struct D2UnitStrc;

struct D2SkillStrc
{
    char _unk0x00[0x40];
    int nLevel;                                      // +0x40
    char _unk0x44[0x8];
    int nOwnerGUID;                                  // +0x4C
};

int sub_00000001403400A0(D2UnitStrc* pUnit, D2SkillStrc* pSkill, unsigned char nValue);   // 0x00000001403400A0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int sub_0000000140300C70(unsigned char nDataSet, int nClassId);   // 0x0000000140300C70

// 0x000000014033D1E0
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus, unsigned char nValue)
{
#line 2585 "D2Common\\src\\Skills\\Skills.cpp"
    D2_ASSERT(pUnit);

    if (pUnit && pSkill)
    {
        int nSkillLevel = pSkill->nLevel;
        if (bBonus && pSkill->nOwnerGUID == -1)
        {
            nSkillLevel += sub_00000001403400A0(pUnit, pSkill, nValue);
        }

        nSkillLevel = D2_MAX(nSkillLevel, 0);
        return D2_MIN(nSkillLevel, sub_0000000140300C70(UNITS_GetDataSet(pUnit), 0));
    }

    return 0;
}
