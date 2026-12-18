// 0x000000014033F130  D2Common Skills.cpp: stores the pointer at +0x18 of the skill (asserts the skill).
#include "D2Assert.h"

struct D2SkillStrc
{
    char _unk0x00[0x18];
    void* pUnk0x18;                                  // +0x18
};

// 0x000000014033F130
void sub_000000014033F130(D2SkillStrc* pSkill, void* pValue)
{
    if (!pSkill)
    {
#line 826 "D2Common\\src\\Skills\\Skills.cpp"
        D2_ASSERT(pSkill);
        return;
    }
    pSkill->pUnk0x18 = pValue;
}
