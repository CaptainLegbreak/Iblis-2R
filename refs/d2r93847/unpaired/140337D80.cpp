// The skill's value at +0x2C, or 8 when there is no record or the value is negative.

struct D2SkillsTxt
{
    short nSkillId;                                  // +0x00
    char _unk0x02[0x22];
    unsigned char nFlags24;                          // +0x24
    char _unk0x25[0x2];
    unsigned char nFlags27;                          // +0x27
    char _unk0x28[0x4];
    char nValue0x2C;                                 // +0x2C
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790

// 0x0000000140337D80
int sub_0000000140337D80(unsigned char nDataSet, int nSkill)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkill);
    if (!pSkillsTxtRecord || pSkillsTxtRecord->nValue0x2C < 0)
    {
        return 8;
    }

    return pSkillsTxtRecord->nValue0x2C;
}
