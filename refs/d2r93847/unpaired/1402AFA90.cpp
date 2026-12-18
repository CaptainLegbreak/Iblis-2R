// 0x00000001402AFA90  Source/D2Client/Skills/SkillsAma.cpp
// D2R-only client start function 59 (skills.txt cltstfunc), used by Cleave and Goatman Cleave: passes a value
// of the skill's record (+0x1D8) to 0x140214E30. The record is looked up twice, as the original does.

struct D2UnitStrc;

struct D2SkillsTxt
{
    char _unk0x00[0x1D8];
    int n1D8;                                        // +0x1D8
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
void sub_0000000140214E30(D2UnitStrc* pUnit, int nValue);   // 0x0000000140214E30

// 0x00000001402AFA90
int sub_00000001402AFA90(D2UnitStrc* pUnit, int nSkillId)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    if (!SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId))
    {
        return 0;
    }

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    sub_0000000140214E30(pUnit, !pSkillsTxtRecord ? 0 : pSkillsTxtRecord->n1D8);
    return 1;
}
