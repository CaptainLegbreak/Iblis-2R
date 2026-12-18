// 0x0000000140563D90  Source/D2Game/Skills/SkilPal.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo065_BasicAura (1.14d 0x005CF010, Source/D2Game/SKILLS/SkilPal.cpp) and D2MOO
// (MIT), in the shape of the verified SrvDo082 (queue/matched/140564260): D2R adds the cast id, asserts the aura
// states against the states count, and skips the target pulse when 0x140432C40 handles it.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;
struct D2WarlockDamageContext;
struct D2WarlockDamagePayload;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2SkillsTxt
{
    char _unk0x00[0x70];
    unsigned int dwAuraFilter;                       // +0x70
    short aAuraStatIds74[6];                         // +0x74
    char _unk0x80[0x4];
    int dwAuraRangeCalc;                             // +0x84
    unsigned int dwAuraStatCalc[6];                  // +0x88
    short nAuraSourceState;                          // +0xA0
    short nAuraTargetState;                          // +0xA2
    char _unk0xA4[0x10];
    short nPassiveState;                             // +0xB4
    char _unk0xB6[0x4];
    short nPassiveStat[14];                          // +0xBA
    unsigned int dwPassiveCalc[14];                  // +0xD8
};

struct D2DataTables
{
    char _unk0x000[0x298];
    unsigned long long nStates;                      // +0x298
    char _unk0x2A0[0x1260 - 0x2A0];
    unsigned long long nItemStatCostTxtRecordCount;  // +0x1260
};

struct D2BasicAuraParamStrc
{
    int nAuraState;                                  // +0x00
    int nSkillId;                                    // +0x04
    int nSkillLevel;                                 // +0x08
    int nCastId;                                     // +0x0C
    int nDuration;                                   // +0x10
    int nAuraStat[14];                               // +0x14
    int nAuraStatCalcValue[14];                      // +0x4C
    int nAffectedUnits;                              // +0x84
    D2StatListStrc* pStatList;                       // +0x88
    int nPassiveState;                               // +0x90
    int unk0x94[3];                                  // +0x94
};

typedef int (*DamageFinderCallback)(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int sub_0000000140338110(unsigned char nDataSet, int nSkillId, int nSkillLevel);   // 0x0000000140338110
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int sub_0000000140434CC0(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel);   // 0x0000000140434CC0
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
int sub_00000001405616F0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);   // 0x00000001405616F0
void sub_0000000140432AE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int (*pfCallback)(D2GameStrc*, D2UnitStrc*, void*), D2BasicAuraParamStrc* pArgs);   // 0x0000000140432AE0
// iblis: differs the aura iterator, typed by what this caller passes: the game, the caster, a unit callback and its argument block
void STATLIST_SetStatIfListIsValid(unsigned char nDataSet, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7C00
// iblis: differs the callers pass the data set first (ecx is the byte), as the verified callers declare it (0x14051DE30)
bool sub_0000000140432C40(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x0000000140432C40
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, unsigned int nTargetFilter, DamageFinderCallback pCallback, const D2WarlockDamagePayload* pPayload, int nFlags, const char* szFile, int nLine);   // 0x00000001404327D0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void sub_0000000140436A80(D2UnitStrc* pUnit, int nManaCost);   // 0x0000000140436A80

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

inline int GetStatesCount(unsigned char nDataSet)
{
    return NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nStates);
}

inline int GetItemStatCostCount(unsigned char nDataSet)
{
    return NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nItemStatCostTxtRecordCount);
}

// 0x0000000140563D90
int SKILLS_SrvDo065_BasicAura(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nManaCost = sub_0000000140338110(pGame->nDataSet, nSkillId, nSkillLevel);
    const int nMana = STATLIST_UnitGetStatValue(pUnit, 8, 0);

    D2BasicAuraParamStrc args = {};
    args.nSkillId = nSkillId;
    args.nSkillLevel = nSkillLevel;
    args.nCastId = GetUnitCastId(pUnit);
    args.nDuration = sub_0000000140434CC0(pGame, pUnit, pSkillsTxtRecord, nSkillId, nSkillLevel) - pGame->dwGameFrame + 1;
    if (pSkillsTxtRecord->nPassiveState > 0)
    {
        args.nPassiveState = pSkillsTxtRecord->nPassiveState;
    }

    if (UNITS_GetUnitType(pUnit) != 0 || nMana >= nManaCost)
    {
        for (long long i = 0; i < 6; ++i)
        {
            const int nAuraStat = pSkillsTxtRecord->aAuraStatIds74[i];
            if (nAuraStat < 0)
            {
                break;
            }

            args.nAuraStat[i] = nAuraStat;
            args.nAuraStatCalcValue[i] = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraStatCalc[i], nSkillId, nSkillLevel);
        }
    }

#line 552 "D2Game\\src\\Skills\\SkilPal.cpp"
    D2_ASSERT(pSkillsTxtRecord->nAuraSourceState >= -1 && pSkillsTxtRecord->nAuraSourceState < GetStatesCount(pGame->nDataSet));
    if (pSkillsTxtRecord->nAuraSourceState > 0 && pSkillsTxtRecord->nAuraSourceState < GetStatesCount(pGame->nDataSet))
    {
        args.nAuraState = pSkillsTxtRecord->nAuraSourceState;
        sub_0000000140432AE0(pGame, pUnit, sub_00000001405616F0, &args);

        if (args.pStatList && nMana > nManaCost && pSkillsTxtRecord->nPassiveState <= 0)
        {
            for (int i = 0; i < 14; ++i)
            {
                const int nStat = pSkillsTxtRecord->nPassiveStat[i];
                const int nValue = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwPassiveCalc[i], nSkillId, nSkillLevel);
                if (nValue && nStat > 0 && nStat < GetItemStatCostCount(pGame->nDataSet))
                {
                    STATLIST_SetStatIfListIsValid(pGame->nDataSet, args.pStatList, nStat, nValue, 0);
                }
            }
        }
    }

#line 572 "D2Game\\src\\Skills\\SkilPal.cpp"
    D2_ASSERT(pSkillsTxtRecord->nAuraTargetState >= -1 && pSkillsTxtRecord->nAuraTargetState < GetStatesCount(pGame->nDataSet));
    if (pSkillsTxtRecord->nAuraTargetState >= 0 && pSkillsTxtRecord->nAuraTargetState < GetStatesCount(pGame->nDataSet))
    {
        args.nAuraState = pSkillsTxtRecord->nAuraTargetState;
        const int nAuraRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
        if (!sub_0000000140432C40(pGame, pUnit, pSkillsTxtRecord, nSkillId, nSkillLevel))
        {
#line 582 "D2Game\\src\\Skills\\SkilPal.cpp"
            SKILLS_IterateAuraTargets(pGame, pUnit, 0, 0, nAuraRange, pSkillsTxtRecord->dwAuraFilter, reinterpret_cast<DamageFinderCallback>(sub_00000001405616F0), reinterpret_cast<const D2WarlockDamagePayload*>(&args), 1, __FILE__, __LINE__);
        }

        if (nManaCost > 0 && UNITS_GetUnitType(pUnit) == 0)
        {
            if (args.nAffectedUnits > 0)
            {
                STATES_ToggleState(pUnit, 85, 1);
                sub_0000000140436A80(pUnit, nManaCost);
            }
            else
            {
                STATES_ToggleState(pUnit, 85, 0);
            }
        }
    }

    return 1;
}
