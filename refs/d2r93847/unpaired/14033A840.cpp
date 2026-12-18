// Skills.cpp: the skill's flag byte at +0x26 masked by the flag constant at 0x141D996D4, or 0 without a record.

struct D2SkillsTxt
{
    char _unk0x00[0x26];
    unsigned char nFlags26;                          // +0x26
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
extern const unsigned int g_0000000141D996D4;   // 0x0000000141D996D4
// iblis: differs the mask is read as a dword (and eax,dword ptr [g]); other units use it as unsigned int / int too

// 0x000000014033A840
unsigned int sub_000000014033A840(unsigned char nDataSet, int nSkillId)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    return pSkillsTxtRecord->nFlags26 & g_0000000141D996D4;
}
