// 0x0000000140339D00  D2Common\src\Skills\Skills.cpp
// Reads a signed byte of the skill's Skills.txt record (+0x2C); 8 means none.
#include "D2Assert.h"

struct D2SkillsTxt
{
    short nSkillId;
    char _unk0x02[0x2A];
    char nValue0x2C;
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataFlag, int nSkillId);   // 0x0000000140097790

// 0x0000000140339D00
int sub_0000000140339D00_GetSkillsTxtByte(unsigned char nDataFlag, int nSkillId, int* pValue)
{
#line 3579 "D2Common\\src\\Skills\\Skills.cpp"
    D2_ASSERT(pValue);

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataFlag, nSkillId);
    char c = pSkillsTxtRecord ? pSkillsTxtRecord->nValue0x2C : -1;
    int nValue = c;
    if (c < 0)
        nValue = 8;
    *pValue = nValue;
    return nValue != 8;
}
