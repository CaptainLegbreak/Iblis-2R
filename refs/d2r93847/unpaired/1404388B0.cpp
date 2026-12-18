// 0x00000001404388B0  Source/D2Game/Skills/Skills.cpp
// Based on Iblis-Codex D2GAME_RefreshPassiveSkills (Source/D2Game/SKILLS/Skills.cpp): turns on the passive state of
// every skill that has one and refreshes that skill. D2R asserts the skill list and looks the passive state up by the
// unit's data set.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillStrc;
struct D2SkillListStrc;

D2SkillListStrc* UNITS_GetSkillList(D2UnitStrc* pUnit);   // 0x000000014034B6E0
D2SkillStrc* SKILLS_GetFirstSkillFromSkillList(D2SkillListStrc* pData); // 0x000000014033D450
D2SkillStrc* SKILLS_GetNextSkill(D2SkillStrc* pData);   // 0x000000014033D930
int sub_000000014033E080(D2SkillStrc* pSkill, const char* szFile, int nLine);   // 0x000000014033E080
// iblis: differs this caller passes the file and line (rdx, r8d) of the 1.14d getter; the verified body does not read them
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);                                        // 0x000000014034A0E0
int sub_0000000140337720(unsigned char nDataSet, int nSkillId);   // 0x0000000140337720
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void sub_0000000140337890(D2UnitStrc* pUnit, int nSkillId, int nArg);   // 0x0000000140337890

// 0x00000001404388B0
void D2GAME_RefreshPassiveSkills(D2UnitStrc* pUnit)
{
    D2SkillListStrc* pSkillList = UNITS_GetSkillList(pUnit);
#line 5005 "D2Game\\src\\Skills\\Skills.cpp"
    D2_ASSERT(pSkillList);
    if (pSkillList)
    {
        for (D2SkillStrc* i = SKILLS_GetFirstSkillFromSkillList(pSkillList); i; i = SKILLS_GetNextSkill(i))
        {
#line 5013 "D2Game\\src\\Skills\\Skills.cpp"
            const int nSkillId = sub_000000014033E080(i, __FILE__, __LINE__);
            const int nPassiveState = sub_0000000140337720(UNITS_GetDataSet(pUnit), nSkillId);
            if (nPassiveState > 0)
            {
                STATES_ToggleState(pUnit, nPassiveState, 1);
                sub_0000000140337890(pUnit, nSkillId, 0);
            }
        }
    }
}
