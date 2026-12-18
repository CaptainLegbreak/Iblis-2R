// 0x0000000140577F00  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvSt57_Rabies (1.14d, SkillDruid.cpp). D2R's start function only checks the
// used skill and the aura state and clears the skill's byte at +0x24; the hit and damage evaluation moved out.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    unsigned char nParam1;                           // +0x24
};

struct D2SkillsTxt
{
    char _unk0x00[0xA0];
    short nAuraSourceState;                          // +0xA0
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_000000014033E080(D2SkillStrc* pSkill, const char* szFile, int nLine);   // 0x000000014033E080
// iblis: differs this caller passes the file and line (rdx, r8d) of the 1.14d getter; the verified body does not read them
int sub_00000001402141A0(unsigned char nDataSet);   // 0x00000001402141A0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0

// 0x0000000140577F00
int sub_0000000140577F00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill || sub_000000014033E080(pSkill, "D2Game\\src\\Skills\\SkillDruid.cpp", 786) != nSkillId)
    {
        return 0;
    }

    pSkill->nParam1 = 0;

    if (pSkillsTxtRecord->nAuraSourceState >= 0 && pSkillsTxtRecord->nAuraSourceState < sub_00000001402141A0(pGame->nDataSet) && !STATES_CheckState(pUnit, pSkillsTxtRecord->nAuraSourceState))
    {
        return 0;
    }

    return 1;
}
