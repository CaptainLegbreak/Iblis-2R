// 0x00000001402B9880  Source/D2Client/Skills/SkillsEMon.cpp
// D2R-only client start function 56 (skills.txt cltstfunc), used by Consume: the used skill ends 40 frames per
// point of the skill's second calc (at least 1) from now, and the unit gets state 12.

struct D2UnitStrc;

struct D2SkillsTxt
{
    char _unk0x00[0x194];
    int dwCalc2;                                     // +0x194
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int n24;                                         // +0x24
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
int sub_000000014008B300();   // 0x000000014008B300
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0

// 0x00000001402B9880
int sub_00000001402B9880(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nDuration = sub_00000001403B5160(nDataSet, pUnit, pSkillsTxtRecord->dwCalc2, nSkillId, nSkillLevel);
    pSkill->n24 = sub_000000014008B300() + 40 * (nDuration < 1 ? 1 : nDuration);
    if (!STATES_CheckState(pUnit, 12))
    {
        STATES_ToggleState(pUnit, 12, 1);
    }

    return 1;
}
