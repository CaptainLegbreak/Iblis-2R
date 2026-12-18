// 0x0000000140564260  Source/D2Game/Skills/SkilPal.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo082_Redemption (1.14d, Source/D2Game/SKILLS/SkilPal.cpp) and D2MOO (MIT): the
// basic aura on the caster (its passive stats, only while the caster can pay the mana), then, out of town, the
// redemption pulse over the aura's targets; a player that redeemed someone pays the mana and stops regenerating it.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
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
    char _unk0x74[0x10];
    int dwAuraRangeCalc;                             // +0x84
    char _unk0x88[0x18];
    short nAuraSourceState;                          // +0xA0
    char _unk0xA2[0x12];
    short nPassiveState;                             // +0xB4
    char _unk0xB6[0x4];
    short nPassiveStat[14];                          // +0xBA
    unsigned int dwPassiveCalc[14];                  // +0xD8
};

struct D2DataTables
{
    char _unk0x00[0x298];
    unsigned long long nStates;                      // +0x298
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
    int unk0x84[3];                                  // +0x84
    int nPassiveState;                               // +0x90
    int unk0x94[3];                                  // +0x94
};

struct D2RedemptionAuraParamStrc
{
    int nSkillId;                                    // +0x00
    int nSkillLevel;                                 // +0x04
    int nCastId;                                     // +0x08
    int nRedeemed;                                   // +0x0C
};

using AuraCallback = int (*)(D2WarlockDamageContext*, D2UnitStrc*);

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
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
bool sub_0000000140432C40(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel);   // 0x0000000140432C40
int sub_0000000140565E60(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget);   // 0x0000000140565E60
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, unsigned int nFilter, AuraCallback pfCallback, const D2WarlockDamagePayload* pArgs, int a9, const char* szFile, int nLine);   // 0x00000001404327D0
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

// 0x0000000140564260
int SKILLS_SrvDo082_Redemption(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

#line 2032 "D2Game\\src\\Skills\\SkilPal.cpp"
    D2_ASSERT(pSkillsTxtRecord->nAuraSourceState >= 0 && pSkillsTxtRecord->nAuraSourceState < GetStatesCount(pGame->nDataSet));
    if (pSkillsTxtRecord->nAuraSourceState < 0 || pSkillsTxtRecord->nAuraSourceState >= GetStatesCount(pGame->nDataSet))
    {
        return 0;
    }

    const int nManaCost = sub_0000000140338110(pGame->nDataSet, nSkillId, nSkillLevel);
    const int nMana = STATLIST_UnitGetStatValue(pUnit, 8, 0);
    const int nDuration = sub_0000000140434CC0(pGame, pUnit, pSkillsTxtRecord, nSkillId, nSkillLevel) - pGame->dwGameFrame + 1;

    D2BasicAuraParamStrc args = {};
    args.nSkillId = nSkillId;
    args.nSkillLevel = nSkillLevel;
    args.nCastId = GetUnitCastId(pUnit);
    args.nDuration = nDuration;
    args.nAuraState = pSkillsTxtRecord->nAuraSourceState;
    if (pSkillsTxtRecord->nPassiveState > 0)
    {
        args.nPassiveState = pSkillsTxtRecord->nPassiveState;
    }

    for (long long i = 0; i < 14; ++i)
    {
        const int nStat = pSkillsTxtRecord->nPassiveStat[i];
        args.nAuraStat[i] = nStat;
        if (nStat >= 0)
        {
            if (UNITS_GetUnitType(pUnit) != 0 || nMana >= nManaCost)
            {
                args.nAuraStatCalcValue[i] = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwPassiveCalc[i], nSkillId, nSkillLevel);
            }
        }
    }

    sub_0000000140432AE0(pGame, pUnit, sub_00000001405616F0, &args);

    if (DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit)))
    {
        return 1;
    }

    D2RedemptionAuraParamStrc redemptionArgs;
    redemptionArgs.nSkillId = nSkillId;
    redemptionArgs.nSkillLevel = nSkillLevel;
    redemptionArgs.nCastId = GetUnitCastId(pUnit);
    const int nAuraRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    if (!sub_0000000140432C40(pGame, pUnit, pSkillsTxtRecord, nSkillId, nSkillLevel))
    {
#line 2079 "D2Game\\src\\Skills\\SkilPal.cpp"
        SKILLS_IterateAuraTargets(pGame, pUnit, 0, 0, nAuraRange, pSkillsTxtRecord->dwAuraFilter, sub_0000000140565E60, (const D2WarlockDamagePayload*)&redemptionArgs, 1, __FILE__, __LINE__);
    }

    if (nManaCost > 0 && UNITS_GetUnitType(pUnit) == 0)
    {
        if (redemptionArgs.nRedeemed > 0)
        {
            STATES_ToggleState(pUnit, 85, 1);
            sub_0000000140436A80(pUnit, nManaCost);
        }
        else
        {
            STATES_ToggleState(pUnit, 85, 0);
        }
    }

    return 1;
}
