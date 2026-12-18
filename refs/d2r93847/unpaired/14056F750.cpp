// 0x000000014056F750  Source/D2Game/Skills/SkillAss.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo047_CloakOfShadows (1.14d, Source/D2Game/SKILLS/SkillAss.cpp) and D2MOO (MIT):
// the caster gets the aura state with its passive stats (D2R has fourteen), and, unless 0x140432C40 refuses the aura,
// the units in range get the aura target state with the six aura stats (the blz::array pair of 0x140556F70).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2WarlockDamageContext;
struct D2WarlockDamagePayload;

using Size = unsigned long long;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x70];
    unsigned int dwAuraFilter;                       // +0x70
    short aAuraStatIds74[6];                         // +0x74  (wAuraStat[0..5] in Iblis-Codex)
    int dwAuraLenCalc;                               // +0x80
    int dwAuraRangeCalc;                             // +0x84
    unsigned int dwAuraStatCalc[6];                  // +0x88
    short nAuraSourceState;                          // +0xA0  (aurastate, the caster's own state)
    short wAuraTargetState;                          // +0xA2
    char _unk0xA4[0x16];
    short wPassiveStat[14];                          // +0xBA
    char _unk0xD6[0x2];
    unsigned int dwPassiveCalc[14];                  // +0xD8
};

struct D2DataTables
{
    char _unk0x00[0x298];
    unsigned long long nStatesTxtRecordCount;        // +0x298
};

struct StateListParams
{
    D2UnitStrc* pCaster;                             // +0x00
    D2UnitStrc* pTarget;                             // +0x08
    int nSkillId;                                    // +0x10
    int nSkillLevel;                                 // +0x14
    int nDuration;                                   // +0x18
    int nExpireFrame;                                // +0x1C  (nStat in Iblis-Codex)
    int nFlags;                                      // +0x20  (nStatValue in Iblis-Codex)
    int nState;                                      // +0x24
    void* pCallback;                                 // +0x28
};

// What the aura callback gets for every unit in range.
struct D2SrvDo47Strc
{
    int nSkillId;                                    // +0x00
    int nSkillLevel;                                 // +0x04
    int nDuration;                                   // +0x08
    int nAuraTargetState;                            // +0x0C
    int nAuraStat[6];                                // +0x10
    int nAuraStatCalcValue[6];                       // +0x28
};

typedef int (*DamageFinderCallback)(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2StatListStrc* sub_0000000140433D20(StateListParams* pParams);   // 0x0000000140433D20
void sub_0000000140436240(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x0000000140436240
void STATLIST_SetStatIfListIsValid(unsigned char, D2StatListStrc*, int, int, unsigned short);   // 0x00000001402F7C00
// iblis: differs every call here passes the data set in ecx and the stat list in rdx, as the other skill callers declare it
void sub_00000001403355A0(D2UnitStrc*, int, int);   // 0x00000001403355A0
int sub_00000001402141A0(unsigned char nDataSet);   // 0x00000001402141A0
bool sub_0000000140432C40(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x0000000140432C40
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, unsigned int nTargetFilter, DamageFinderCallback pCallback, const D2WarlockDamagePayload* pPayload, int nFlags, const char* szFile, int nLine);   // 0x00000001404327D0
int sub_0000000140572610(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget);   // 0x0000000140572610

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x000000014056F750
int SKILLS_SrvDo047_CloakOfShadows(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

#line 2078 "D2Game\\src\\Skills\\SkillAss.cpp"
    D2_ASSERT(pSkillsTxtRecord->nAuraSourceState >= 0 && pSkillsTxtRecord->nAuraSourceState < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount));
    if (pSkillsTxtRecord->nAuraSourceState < 0 || pSkillsTxtRecord->nAuraSourceState >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount)
        || STATES_CheckState(pUnit, pSkillsTxtRecord->nAuraSourceState))
    {
        return 0;
    }

    StateListParams tParams;
    tParams.pCaster = pUnit;
    tParams.pTarget = pUnit;
    tParams.nSkillId = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nDuration = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    tParams.nExpireFrame = pSkillsTxtRecord->wPassiveStat[0];
    tParams.nFlags = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwPassiveCalc[0], nSkillId, nSkillLevel);
    tParams.nState = pSkillsTxtRecord->nAuraSourceState;
    tParams.pCallback = sub_0000000140436240;

    D2StatListStrc* pStatList = sub_0000000140433D20(&tParams);
    if (!pStatList)
    {
        return 0;
    }

    for (int i = 1; i < 14; ++i)
    {
        if (pSkillsTxtRecord->wPassiveStat[i] >= 0)
        {
            const int nValue = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwPassiveCalc[i], nSkillId, nSkillLevel);
            if (nValue)
            {
                STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, pSkillsTxtRecord->wPassiveStat[i], nValue, 0);
            }
        }
    }

    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, 350, nSkillId, 0);
    STATLIST_SetStatIfListIsValid(pGame->nDataSet, pStatList, 351, nSkillLevel, 0);
    sub_00000001403355A0(pUnit, pSkillsTxtRecord->nAuraSourceState, 1);

#line 2123 "D2Game\\src\\Skills\\SkillAss.cpp"
    D2_ASSERT(pSkillsTxtRecord->wAuraTargetState >= -1 && pSkillsTxtRecord->wAuraTargetState < sub_00000001402141A0(pGame->nDataSet));
    if (pSkillsTxtRecord->wAuraTargetState < 0 || pSkillsTxtRecord->wAuraTargetState >= sub_00000001402141A0(pGame->nDataSet))
    {
        return 0;
    }

    D2SrvDo47Strc args;
    args.nSkillId = nSkillId;
    args.nSkillLevel = nSkillLevel;
    args.nDuration = tParams.nDuration;
    args.nAuraTargetState = pSkillsTxtRecord->wAuraTargetState;
    for (int i = 0; i < 6; ++i)
    {
        args.nAuraStat[i] = pSkillsTxtRecord->aAuraStatIds74[i];
        args.nAuraStatCalcValue[i] = 0;
        if (pSkillsTxtRecord->aAuraStatIds74[i] >= 0)
        {
            args.nAuraStatCalcValue[i] = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraStatCalc[i], nSkillId, nSkillLevel);
        }
    }

    if (!sub_0000000140432C40(pGame, pUnit, pSkillsTxtRecord, nSkillId, nSkillLevel))
    {
        const int nRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
        SKILLS_IterateAuraTargets(pGame, pUnit, 0, 0, nRange, pSkillsTxtRecord->dwAuraFilter, sub_0000000140572610, reinterpret_cast<const D2WarlockDamagePayload*>(&args), 1, "D2Game\\src\\Skills\\SkillAss.cpp", 2149);
    }

    return 1;
}
