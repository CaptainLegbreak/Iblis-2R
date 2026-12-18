// When the unit's skill has flag bit 0 set, also sets bit 1.

struct D2UnitStrc;
struct D2SkillStrc;

D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nFlags);   // 0x000000014033DD40
int SKILLS_GetFlags(D2SkillStrc* pSkill);   // 0x000000014033CC00
void SKILLS_SetFlags(D2SkillStrc* ptSkill, int nValue);   // 0x000000014033EC20

// 0x000000014022CF00
void sub_000000014022CF00(D2UnitStrc* pUnit, int nSkillId)
{
    D2SkillStrc* pSkill = sub_000000014033DD40_GetSkill(pUnit, nSkillId, 0);
    const int nFlags = SKILLS_GetFlags(pSkill);
    if (nFlags & 1)
    {
        SKILLS_SetFlags(pSkill, nFlags | 2);
    }
}
