struct D2GameStrc { unsigned char pad0000[0x106]; unsigned char nDataSet; };
struct D2SkillStrc { unsigned char pad0000[0x28]; unsigned char nField28; unsigned char pad0029[7]; int nField30; };
struct D2UnitStrc;
struct D2SkillsTxt;
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char, int); // 0x0000000140097790
D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc*, int, int); // 0x000000014033DD40
// 0x0000000140555640
int SKILLS_InitializeSkillFields(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId)
{
    if (SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId))
    {
        if (D2SkillStrc* pSkill = sub_000000014033DD40_GetSkill(pUnit, nSkillId, 0))
        {
            pSkill->nField28 = 1;
            pSkill->nField30 = -1;
            return 1;
        }
    }
    return 0;
}
