// 0x0000000140430240  Source/D2Game/Skills/Skills.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo002_Kick_PowerStrike_..._FireClaws (1.14d, Source/D2Game/SKILLS/Skills.cpp) and
// D2MOO (MIT): the plain melee skills. D2R first gives the caster the skill's own state (with its aura stats), then
// strikes through the hit frame; on a hit the target gets the skill's server overlay and its target state for the
// aura length.
#include "D2Assert.h"

struct D2StatListStrc;
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2SkillsTxt
{
    char _unk0x00[0x6E];
    short wSrvOverlay;                               // +0x6E
    char _unk0x70[0x10];
    unsigned int dwAuraLenCalc;                      // +0x80
    char _unk0x84[0x1C];
    short nAuraSourceState;                          // +0xA0
    short nAuraTargetState;                          // +0xA2
};

struct D2DataTables
{
    char _unk0x00[0x298];
    unsigned long long nStatesTxtRecordCount;        // +0x298
    char _unk0x2A0[0xF90];
    unsigned long long nOverlayRecords;              // +0x1230
};

typedef void (*StatListRemoveCallback)(unsigned char, D2UnitStrc*, int, D2StatListStrc*);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void STATLIST_SetState(D2StatListStrc* list, int state);   // 0x00000001402F72F0
void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
void STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StatListRemoveCallback pfCallback);   // 0x00000001402F7A50
void sub_0000000140436240(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x0000000140436240
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void sub_0000000140574480(D2UnitStrc*, D2StatListStrc*, const D2SkillsTxt*, int, int);   // 0x0000000140574480
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
bool sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0
// iblis: differs this caller tests al after the call: the hit frame reports whether it struck
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay, int nArg);   // 0x0000000140349020
int sub_00000001402141A0(unsigned char nDataSet);   // 0x00000001402141A0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nFrame, int nArg5, int nArg6, int nArg7);   // 0x000000014048B720

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

inline int DATATBLS_GetOverlayCount(unsigned char nDataSet)
{
    return NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nOverlayRecords);
}

// 0x0000000140430240
int SKILLS_SrvDo002_Kick_PowerStrike_MonIceSpear_Impale_Bash_Stun_Concentrate_BearSmite_Vengeance_Berserk_FireClaws(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

#line 2496 "D2Game\\src\\Skills\\Skills.cpp"
    D2_ASSERT(pSkillsTxtRecord->nAuraSourceState >= -1 && pSkillsTxtRecord->nAuraSourceState < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount));
    if (pSkillsTxtRecord->nAuraSourceState > 0 && pSkillsTxtRecord->nAuraSourceState < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount))
    {
        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, pSkillsTxtRecord->nAuraSourceState);
        if (!pStatList)
        {
#line 2502 "D2Game\\src\\Skills\\Skills.cpp"
            const int nUnitGUID = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
            const int nUnitType = UNITS_GetUnitType(pUnit);
            pStatList = STATLIST_AllocStatList(4, 0, nUnitType, nUnitGUID);
            if (!pStatList)
            {
                return 1;
            }

            STATLIST_SetState(pStatList, pSkillsTxtRecord->nAuraSourceState);
            STATLIST_MergeStatLists(pUnit, pStatList, 1);
            STATLIST_SetStatRemoveCallback(pStatList, sub_0000000140436240);
        }

        STATES_ToggleState(pUnit, pSkillsTxtRecord->nAuraSourceState, 1);
        sub_0000000140574480(pUnit, pStatList, pSkillsTxtRecord, nSkillId, nSkillLevel);
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    const bool bHit = sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!bHit || !pTarget)
    {
        return 1;
    }

    if (pSkillsTxtRecord->wSrvOverlay > 0 && pSkillsTxtRecord->wSrvOverlay <= DATATBLS_GetOverlayCount(pGame->nDataSet))
    {
        UNITS_SetOverlay(pTarget, pSkillsTxtRecord->wSrvOverlay, 0);
    }

    if (pSkillsTxtRecord->nAuraTargetState >= 0 && pSkillsTxtRecord->nAuraTargetState < sub_00000001402141A0(pGame->nDataSet))
    {
        int nExpireFrame = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
        if (nExpireFrame < 1)
        {
            nExpireFrame = 1;
        }
        nExpireFrame += pGame->dwGameFrame;

        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pTarget, pSkillsTxtRecord->nAuraTargetState);
        if (!pStatList)
        {
#line 2538 "D2Game\\src\\Skills\\Skills.cpp"
            const int nUnitGUID = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
            const int nUnitType = UNITS_GetUnitType(pTarget);
            pStatList = STATLIST_AllocStatList(2, nExpireFrame, nUnitType, nUnitGUID);
            if (!pStatList)
            {
                return 1;
            }
        }

        EVENT_SetEvent(pGame, pTarget, 12, nExpireFrame, 0, 0, 0);
        STATES_ToggleState(pTarget, pSkillsTxtRecord->nAuraTargetState, 1);
        STATLIST_SetState(pStatList, pSkillsTxtRecord->nAuraTargetState);
        STATLIST_MergeStatLists(pTarget, pStatList, 1);
        STATLIST_SetStatRemoveCallback(pStatList, sub_0000000140436240);
        sub_0000000140574480(pTarget, pStatList, pSkillsTxtRecord, nSkillId, nSkillLevel);
    }

    return 1;
}
