// 0x000000014057DBA0  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvSt53_MonInferno (1.14d, SkillMonst.cpp).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x170 - 0x107];
    int dwGameFrame;                                 // +0x170
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
};

struct D2SkillsTxt
{
    char _unk0x00[0x194];
    int dwCalc194;                                   // +0x194
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0

// 0x000000014057DBA0
int sub_000000014057DBA0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    int nDelay = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc194, nSkillId, nSkillLevel);
    if (nDelay < 1)
    {
        nDelay = 1;
    }

    pSkill->nParam1 = nDelay + pGame->dwGameFrame;

    if (!STATES_CheckState(pUnit, 12))
    {
        STATES_ToggleState(pUnit, 12, 1);
    }

    return 1;
}
