struct D2SkillsTxt { unsigned char pad0[0x214]; short nRequiredLevel; };
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char, int); // 0x0000000140097790
// 0x00000001403380E0
int SKILLS_GetLevelRequirementForCharges(unsigned char nDataSet, int nSkillId)
{
    const D2SkillsTxt* pSkill = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkill)
        return 0x7FFFFFFF;
    return pSkill->nRequiredLevel;
}
