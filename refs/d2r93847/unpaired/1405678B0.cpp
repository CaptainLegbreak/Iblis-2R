// 0x00000001405678B0  D2Game\src\Skills\SkillBar.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo070_DoubleSwing (1.14d 0x005D8470). D2R alternates by the sequence frame's
// parity, picks the second target through the aura-target search with the first target's id, and both swings go
// through the shared attack helper 0x140567070 with the skill's hit class (+0x24D, 0x80 when unset).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x000[0x24D];
    unsigned char nHitClass;                         // +0x24D
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int UNITS_GetSequenceFrame(const D2UnitStrc* pUnit);   // 0x0000000140349530
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int sub_00000001402153E0(D2UnitStrc* pUnit);   // 0x00000001402153E0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2UnitStrc* sub_00000001404331D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nMonsterId, void* pCallback);   // 0x00000001404331D0
void UNITS_SetTargetUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014034E0C0
void sub_0000000140567070(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, void*, int, int, int, unsigned char, bool);  // 0x0000000140567070
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0

// 0x00000001405678B0
int sub_00000001405678B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (UNITS_GetSequenceFrame(pUnit) % 2)
    {
        UNITS_SetUnitFlag40(pUnit, 1);

        const int nAuraRange = sub_00000001402153E0(pUnit);
        int nTargetGUID = -1;
        if (pTarget)
        {
#line 464 "D2Game\\src\\Skills\\SkillBar.cpp"
            nTargetGUID = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
        }

        pTarget = sub_00000001404331D0(pGame, pUnit, 0, 0, nAuraRange, 0x100003, nTargetGUID, nullptr);
        if (!pTarget)
        {
            return 0;
        }

        UNITS_SetTargetUnit(pUnit, pTarget);
    }
    else if (!pTarget)
    {
        return 0;
    }

    sub_0000000140567070(pGame, pUnit, pTarget, (void*)pSkillsTxtRecord, nSkillId, nSkillLevel, 0, pSkillsTxtRecord->nHitClass ? pSkillsTxtRecord->nHitClass : 0x80, false);
    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    return 1;
}
