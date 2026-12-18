// 0x000000014033DB60  D2Common\src\Skills\Skills.cpp
// From Iblis-Codex's SKILLS_GetRightSkillFromSkillList (1.14d 0x00643960); D2R's assert carries a message.
#include "D2Assert.h"

// D2R's assert with a message: the record holds the stringized message, the reporter gets the message as format.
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
    D2SkillStrc* pRightSkill;
    D2SkillStrc* pUsedSkill;
};

// 0x000000014033DB60
D2SkillStrc* SKILLS_GetRightSkillFromSkillList(D2SkillListStrc* pSkillList)
{
#line 814 "D2Common\\src\\Skills\\Skills.cpp"
    D2_ASSERT_MSG(pSkillList, "[SkillsGetRight] nullptr skillInfo!");
    return pSkillList->pRightSkill;
}
