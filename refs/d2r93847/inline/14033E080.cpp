// Skill/record relationship from D2MOO (MIT). The null result here is specific to this build.
struct D2SkillsTxt { short nSkillId; };
struct D2SkillStrc { D2SkillsTxt* pSkillsTxt; };
// 0x000000014033E080
int sub_000000014033E080(D2SkillStrc* skill)
{
    if (!skill)
        return 0;
    return skill->pSkillsTxt->nSkillId;
}
