// 0x00000001402188B0  Source/D2Client/Skills/Skills.cpp
// After Iblis-Codex SKILLS_ConsumeSkillMana (Source/D2Client/SKILLS/Skills.cpp), client side: the local player pays a
// skill's mana (0x14033AA00 for the level) unless the used skill is that skill cast for an owner, blood mana (0x72)
// is on, it lacks the mana, or the mana cheat (0x142AA6A6A) is set; 0x1400FD830 confirms before the stat changes.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillStrc;

extern bool g_0000000142AA6A6A;   // 0x0000000142AA6A6A

int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_000000014033E080(D2SkillStrc* pSkill, const char* szFile, int nLine);   // 0x000000014033E080
// iblis: differs this caller passes the file and line (rdx, r8d) of the 1.14d getter; the verified body does not read them
int SKILLS_GetOwnerGUID(const D2SkillStrc* pSkill);   // 0x000000014033CC10
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int sub_000000014033AA00(unsigned char nDataSet, int nSkillId, int nSkillLevel);   // 0x000000014033AA00
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
bool sub_00000001400FD830(D2UnitStrc* pUnit, int nValue);   // 0x00000001400FD830
void sub_00000001402F34F0(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F34F0

// 0x00000001402188B0
void sub_00000001402188B0(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
#line 1228 "D2Client\\src\\Skills\\Skills.cpp"
    D2_ASSERT(pUnit == sub_000000014009A480(sub_000000014008B2D0()));

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
#line 1233 "D2Client\\src\\Skills\\Skills.cpp"
    if (pSkill && sub_000000014033E080(pSkill, __FILE__, __LINE__) == nSkillId && SKILLS_GetOwnerGUID(pSkill) != -1)
    {
        return;
    }

    const int nManaCost = sub_000000014033AA00(UNITS_GetDataSet(pUnit), nSkillId, nSkillLevel);
    if (nManaCost > 0 && !STATES_CheckState(pUnit, 0x72) && STATLIST_UnitGetStatValue(pUnit, 8, 0) >= nManaCost && !g_0000000142AA6A6A && sub_00000001400FD830(pUnit, -nManaCost))
    {
        sub_00000001402F34F0(pUnit, 8, -nManaCost, 0);
    }
}
