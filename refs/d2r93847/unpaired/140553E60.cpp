// 0x0000000140553E60  Source/D2Game/Skills/SkillSor.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo018_DefensiveBuff (1.14d, Source/D2Game/SKILLS/SkillSor.cpp) and D2MOO (MIT),
// after its verified D2R sibling 0x140552D00: a timed self-buff with a state-remove callback that carries the
// skill's aura and passive stats, the skill, level and cast id, and registers the skill's aura events.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;
struct D2SkillStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x80];
    int dwAuraLenCalc;                               // +0x80
    char _unk0x84[0x1C];
    short nAuraSourceState;                          // +0xA0
    char _unk0xA2[0x2];
    short aAuraEvents[4];                            // +0xA4
    short aAuraEventFunctions[4];                    // +0xAC
};

struct StateListParams
{
    D2UnitStrc* pCaster;
    D2UnitStrc* pTarget;
    int nSkillId;
    int nSkillLevel;
    int nDuration;
    int nExpireFrame;
    int nFlags;
    int nState;
    void* pCallback;
};

struct D2DataTables
{
    char _unk0x00[0x298];
    unsigned long long nStatesTxtRecordCount;        // +0x298
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
void sub_00000001404370B0(D2UnitStrc* pUnit, int nState, int nParam);   // 0x00000001404370B0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2StatListStrc* sub_0000000140433D20(StateListParams*); // 0x0000000140433D20
void sub_0000000140574480(D2UnitStrc*, D2StatListStrc*, const D2SkillsTxt*, int, int);   // 0x0000000140574480
void sub_0000000140574600(D2UnitStrc*, D2StatListStrc*, const D2SkillsTxt*, int, int);   // 0x0000000140574600
void STATLIST_SetStatIfListIsValid(unsigned char, D2StatListStrc*, int, int, unsigned short); // 0x00000001402F7C00
// iblis: differs the callers pass the data set first (ecx is the byte), as the verified callers declare it (0x14051DE30)
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
int sub_0000000140435920(unsigned char, D2StatListStrc*, int);   // 0x0000000140435920
void sub_0000000140438470(D2GameStrc*, D2UnitStrc*, int, int, int, int, int, const short*, const short*, int);   // 0x0000000140438470

void sub_00000001403355A0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403355A0
void SKILLS_RemoveSelfBuffState(D2StatListStrc*, D2UnitStrc* pUnit, int nState);   // 0x00000001405551F0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x0000000140553E60
int sub_0000000140553E60_DefensiveBuff(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

#line 424 "D2Game\\src\\Skills\\SkillSor.cpp"
    D2_ASSERT(pSkillsTxtRecord->nAuraSourceState >= 0 && pSkillsTxtRecord->nAuraSourceState < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount));
    if (pSkillsTxtRecord->nAuraSourceState < 0 || pSkillsTxtRecord->nAuraSourceState >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);
    sub_00000001404370B0(pUnit, pSkillsTxtRecord->nAuraSourceState, 1);

    StateListParams tParams;
    tParams.nFlags = 0;
    tParams.pCaster = pUnit;
    tParams.pTarget = pUnit;
    tParams.nSkillId = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nDuration = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    tParams.nExpireFrame = -1;
    tParams.nState = pSkillsTxtRecord->nAuraSourceState;
    tParams.pCallback = SKILLS_RemoveSelfBuffState;
    D2StatListStrc* pStatList = sub_0000000140433D20(&tParams);
    if (!pStatList)
    {
        return 0;
    }

    sub_0000000140574480(pUnit, pStatList, pSkillsTxtRecord, nSkillId, nSkillLevel);
    sub_0000000140574600(pUnit, pStatList, pSkillsTxtRecord, nSkillId, nSkillLevel);
    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, 0x15E, nSkillId, 0);
    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, 0x15F, nSkillLevel, 0);
    const int nCastId = sub_0000000140435920(pGame->nDataSet, pStatList, GetUnitCastId(pUnit));
    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, 0xCA, nCastId, 0);
    sub_0000000140438470(pGame, pUnit, nSkillId, nSkillLevel, nCastId, 1, pSkillsTxtRecord->nAuraSourceState, pSkillsTxtRecord->aAuraEvents, pSkillsTxtRecord->aAuraEventFunctions, 4);
    sub_00000001403355A0(pUnit, pSkillsTxtRecord->nAuraSourceState, 1);
    return 1;
}
