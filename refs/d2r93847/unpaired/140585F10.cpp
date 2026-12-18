// 0x0000000140585F10  D2Game\src\Skills\SkillEMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo128_CryHelp (1.14d 0x005D1800). D2R reads the unit types and the target id
// through accessors and range-checks the overlay against the overlay table's count (0x140214160).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2SkillsTxt
{
    char _unk0x000[0x6E];
    short nOverlay;                                  // +0x6E
    char _unk0x070[0x190 - 0x70];
    int dwCalc;                                      // +0x190
};

struct D2AiCmdStrc
{
    D2AiCmdStrc* pNext;                              // +0x00
    D2AiCmdStrc* pPrev;                              // +0x08
    int nCmdParam1;                                  // +0x10
    int nCmdParam2;                                  // +0x14
    int nCmdParam3;                                  // +0x18
    int nCmdParam4;                                  // +0x1C
    int nCmdParam5;                                  // +0x20
    int nCmdParam6;                                  // +0x24
    int nCmdParam7;                                  // +0x28
    int nCmdParam8;                                  // +0x2C
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void sub_00000001404A48A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiCmdStrc* pAiCmd);   // 0x00000001404A48A0
int sub_0000000140214160(unsigned char nTableSet);   // 0x0000000140214160
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay, int nLayer);   // 0x0000000140349020

// 0x0000000140585F10
int sub_0000000140585F10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    const int nType = UNITS_GetUnitType(pUnit);
    if (nType != 1)
    {
        return 0;
    }

    D2AiCmdStrc aiCmd;
    aiCmd.nCmdParam1 = nType;
    aiCmd.nCmdParam2 = UNITS_GetUnitType(pTarget);
#line 320 "D2Game\\src\\Skills\\SkillEMonst.cpp"
    aiCmd.nCmdParam3 = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);

    int nTimeout = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc, nSkillId, nSkillLevel);
    if (nTimeout < 1)
    {
        nTimeout = 1;
    }

    aiCmd.nCmdParam4 = nTimeout + pGame->dwGameFrame;
    sub_00000001404A48A0(pGame, pUnit, &aiCmd);

    if (pSkillsTxtRecord->nOverlay > 0 && pSkillsTxtRecord->nOverlay < sub_0000000140214160(pGame->nDataSet))
    {
        UNITS_SetOverlay(pTarget, pSkillsTxtRecord->nOverlay, 0);
    }

    return 1;
}
