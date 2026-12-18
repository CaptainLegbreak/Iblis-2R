// 0x0000000140216C60  SKILLS_DoUsedSkill (Iblis-Codex D2Client Skills.cpp, 1.14d 0x004C68F0)
// D2R tells the skill level whether the unit is someone else's (not the local player, and not owned by it), and
// the dispatcher takes two more arguments.
// iblis: std:c++17

struct D2UnitStrc;
struct D2SkillStrc;
struct sub_000000014034FBA0_Object;

D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_000000014033E080(D2SkillStrc* pSkill, const char* szFile, int nLine);   // 0x000000014033E080
// iblis: differs the callers pass the file and line (rdx, r8) that the definition no longer reads
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
unsigned int sub_000000014034FBA0(sub_000000014034FBA0_Object* pObject);   // 0x000000014034FBA0
D2UnitStrc* sub_00000001401A2FC0(D2UnitStrc* pUnit);   // 0x00000001401A2FC0
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus, unsigned char nValue);   // 0x000000014033D1E0
// iblis: differs the definition (submitted with 0x14033D1E0) tests the third argument as an int and passes the fourth on as a byte
int sub_0000000140216D20(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nMode, unsigned char bArg5);   // 0x0000000140216D20

// 0x0000000140216C60
int SKILLS_DoUsedSkill(D2UnitStrc* pUnit)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nSkillId = sub_000000014033E080(pSkill, "D2Client\\src\\Skills\\Skills.cpp", 1914);
    D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
    const bool bOther = pUnit != pPlayer
        && (!sub_000000014034FBA0(reinterpret_cast<sub_000000014034FBA0_Object*>(pUnit)) || sub_00000001401A2FC0(pUnit) != pPlayer);
    const int nSkillLevel = sub_000000014033D1E0_GetSkillLevel(pUnit, pSkill, 1, bOther);
    return sub_0000000140216D20(pUnit, nSkillId, nSkillLevel, 0, 1);
}
