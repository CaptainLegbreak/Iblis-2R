// 0x00000001405861F0  Source/D2Game/Skills/SkillEMonst.cpp
// Server skill do function 137 (Iblis-Codex SKILLS_SrvDo137_FenrisRage): the unit feeds on its target corpse: the
// corpse gets state 104 and the unit the skill's aura state. Adapted from Iblis-Codex; D2R asserts the state range
// and sends the state's client message with the cast id.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0xA0];
    short nAuraSourceState;                          // +0xA0
    char _unk0xA2[0x2];
    short aAuraEvents[4];                            // +0xA4
    short aAuraEventFunctions[4];                    // +0xAC
};

struct D2DataTables
{
    char _unk0x00[0x298];
    unsigned long long nStates;                      // +0x298
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int SKILLS_IsFindItemCorpse(D2UnitStrc* pUnit);   // 0x000000014033A510
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void UNITROOM_RefreshUnit(D2UnitStrc* pUnit);   // 0x000000014038EBF0
void sub_0000000140436D30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nState, int nSkillId, int nSkillLevel);   // 0x0000000140436D30
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_0000000140438470(D2GameStrc*, D2UnitStrc*, int, int, int, int, int, const short*, const short*, int);   // 0x0000000140438470

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001405861F0
int SKILLS_SrvDo137_FenrisRage(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

#line 1051 "D2Game\\src\\Skills\\SkillEMonst.cpp"
    D2_ASSERT(pSkillsTxtRecord->nAuraSourceState >= 0 && pSkillsTxtRecord->nAuraSourceState < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStates));
    if (pSkillsTxtRecord->nAuraSourceState < 0 || pSkillsTxtRecord->nAuraSourceState >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStates))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    if (!SKILLS_IsFindItemCorpse(pTarget))
    {
        return 0;
    }

    STATES_ToggleState(pTarget, 104, 1);
    UNITROOM_RefreshUnit(pTarget);
    sub_0000000140436D30(pGame, pUnit, pUnit, pSkillsTxtRecord->nAuraSourceState, nSkillId, nSkillLevel);
    const int nState = pSkillsTxtRecord->nAuraSourceState;
    const int nCastId = GetUnitCastId(pUnit);
    sub_0000000140438470(pGame, pUnit, nSkillId, nSkillLevel, nCastId, 1, nState, pSkillsTxtRecord->aAuraEvents, pSkillsTxtRecord->aAuraEventFunctions, 4);
    return 1;
}
