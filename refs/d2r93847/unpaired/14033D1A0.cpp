// 0x000000014033D1A0  D2Common\src\Skills\Skills.cpp
// From Iblis-Codex's SKILLS_GetLeftSkillFromSkillList (Source/D2Common/SKILLS/Skills.cpp); D2R's assert carries a
// message (same macro as 0x14033DB60, SKILLS_GetRightSkillFromSkillList).
#include "D2Assert.h"

bool D2_ReportAssertMessage(D2AssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50

#define D2_ASSERT_MSG(expr, msg) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, #msg, "Assertion Failed" }; \
        return D2_ReportAssertMessage(&site, msg); }()) __debugbreak(); } } while (0)

struct D2SkillStrc;

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;
    D2SkillStrc* pLeftSkill;
};

// 0x000000014033D1A0
D2SkillStrc* SKILLS_GetLeftSkillFromSkillList(D2SkillListStrc* pSkillList)
{
#line 791 "D2Common\\src\\Skills\\Skills.cpp"
    D2_ASSERT_MSG(pSkillList, "[SkillsGetLeft] nullptr skillInfo!");
    return pSkillList->pLeftSkill;
}
