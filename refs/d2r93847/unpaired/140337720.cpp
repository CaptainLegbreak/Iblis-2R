// The skill's positive value at +0xB4, or 0.

struct D2SkillsTxt
{
    char _unk0x00[0xB4];
    short nValue0xB4;                                // +0xB4
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790

// 0x0000000140337720
int sub_0000000140337720(unsigned char nDataSet, int nSkillId)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord || pSkillsTxtRecord->nValue0xB4 <= 0)
    {
        return 0;
    }

    return pSkillsTxtRecord->nValue0xB4;
}
