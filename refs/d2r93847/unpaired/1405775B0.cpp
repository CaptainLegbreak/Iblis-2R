// 0x00000001405775B0  Source/D2Game/Skills/SkillDruid.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo116_Wearwolf_Wearbear (1.14d, Source/D2Game/SKILLS/SkillDruid.cpp) and D2MOO
// (MIT): shapeshifting toggles the skill's state; casting it again while shifted reverts (with the skill delay), and a
// new shift gets a stat list for the aura length (permanent when the length is zero) with the skill's aura stats.
// D2R asserts the state, lets a skill whose +0x1E4 is 1 switch forms directly, and keeps the length-less list.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;
struct D2SkillStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2SkillsTxt
{
    char _unk0x00[0x80];
    unsigned int dwAuraLenCalc;                      // +0x80
    char _unk0x84[0x1C];
    short nAuraSourceState;                          // +0xA0
    char _unk0xA2[0x142];
    int n1E4;                                        // +0x1E4
};

struct D2DataTables
{
    char _unk0x00[0x298];
    unsigned long long nStatesTxtRecordCount;        // +0x298
};

typedef void (*StatListRemoveCallback)(unsigned char, D2UnitStrc*, int, D2StatListStrc*);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int sub_00000001404370B0(D2UnitStrc* pUnit, int nState, int nParam);   // 0x00000001404370B0
// iblis: differs it returns whether a state of the group was removed (the caller tests eax)
void sub_0000000140436C70(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140436C70
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void STATLIST_SetState(D2StatListStrc* list, int state);   // 0x00000001402F72F0
void STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StatListRemoveCallback pfCallback);   // 0x00000001402F7A50
void sub_00000001405778E0(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x00000001405778E0
void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nFrame, int nArg5, int nArg6, int nArg7);   // 0x000000014048B720
void sub_0000000140574480(D2UnitStrc*, D2StatListStrc*, const D2SkillsTxt*, int, int);   // 0x0000000140574480
void STATLIST_SetStatIfListIsValid(unsigned char, D2StatListStrc*, int, int, unsigned short); // 0x00000001402F7C00
// iblis: differs the callers pass the data set first (ecx is the byte), as the verified callers declare it (0x14051DE30)
D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nArg);   // 0x000000014033DD40
void sub_000000014033EEB0(D2SkillStrc* pSkill, int nMode);   // 0x000000014033EEB0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001405775B0
int SKILLS_SrvDo116_Wearwolf_Wearbear(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

#line 329 "D2Game\\src\\Skills\\SkillDruid.cpp"
    D2_ASSERT(pSkillsTxtRecord->nAuraSourceState >= 0 && pSkillsTxtRecord->nAuraSourceState < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount));
    if (pSkillsTxtRecord->nAuraSourceState < 0 || pSkillsTxtRecord->nAuraSourceState >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    const bool bHadState = STATES_CheckState(pUnit, pSkillsTxtRecord->nAuraSourceState) != 0;
    if (sub_00000001404370B0(pUnit, pSkillsTxtRecord->nAuraSourceState, 1))
    {
        const D2SkillsTxt* pSkillTxt = nullptr;
        if (bHadState || !(pSkillTxt = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId)) || pSkillTxt->n1E4 != 1)
        {
            sub_0000000140436C70(pGame, pUnit, nSkillId, nSkillLevel);
            return 0;
        }
    }

    const int nLength = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    if (STATLIST_GetStatListFromUnitAndState(pUnit, pSkillsTxtRecord->nAuraSourceState))
    {
        return 0;
    }

    D2StatListStrc* pStatList;
    if (nLength > 0)
    {
#line 361 "D2Game\\src\\Skills\\SkillDruid.cpp"
        pStatList = STATLIST_AllocStatList(2, pGame->dwGameFrame + nLength, UNITS_GetUnitType(pUnit), UNITS_GetUnitId(pUnit, __FILE__, __LINE__));
    }
    else
    {
#line 365 "D2Game\\src\\Skills\\SkillDruid.cpp"
        pStatList = STATLIST_AllocStatList(8, 0, UNITS_GetUnitType(pUnit), UNITS_GetUnitId(pUnit, __FILE__, __LINE__));
    }

    if (!pStatList)
    {
        return 0;
    }

    STATLIST_SetState(pStatList, pSkillsTxtRecord->nAuraSourceState);
    STATLIST_SetStatRemoveCallback(pStatList, sub_00000001405778E0);
    STATLIST_MergeStatLists(pUnit, pStatList, 1);
    STATES_ToggleState(pUnit, pSkillsTxtRecord->nAuraSourceState, 1);
    if (nLength > 0)
    {
        EVENT_SetEvent(pGame, pUnit, 12, pGame->dwGameFrame + nLength, 0, 0, 0);
    }

    sub_0000000140574480(pUnit, pStatList, pSkillsTxtRecord, nSkillId, nSkillLevel);
    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, 0x15E, nSkillId, 0);
    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, 0x15F, nSkillLevel, 0);

    D2SkillStrc* pSkill = sub_000000014033DD40_GetSkill(pUnit, nSkillId, 0);
    if (pSkill)
    {
        sub_000000014033EEB0(pSkill, 10);
    }

    return 1;
}
