// 0x000000014055E7E0  Source/D2Game/Skills/SkillNec.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo058_Revive (1.14d 0x005C56C0, Source/D2Game/SKILLS/SkillNec.cpp) and D2MOO
// (MIT): the necromancer revives the targeted corpse as a pet with rerolled hit points (scaled down to the caster's
// level), the summon's passive stats, and the revive state and lifetime (SKILLS_InitializeRevivedMonster, inlined).
#include "D2Assert.h"

struct D2SeedStrc;

struct D2GameStrc
{
    char _unk0x00[0x101];
    unsigned char nGameType;                         // +0x101
    char _unk0x102[0x2];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x1];
    int nField108;                                   // +0x108
    char _unk0x10C[0x64];
    int dwGameFrame;                                 // +0x170
};

struct D2UnitStrc;

struct D2SkillsTxt
{
    char _unk0x00[0x112];
    char nPetType;                                   // +0x112
    unsigned char nSumMode;                          // +0x113
    unsigned int dwPetMax;                           // +0x114
    char _unk0x118[0x78];
    unsigned int dwCalc[2];                          // +0x190
};

struct D2DataTables
{
    char _unk0x00[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;       // +0x12E0
};

struct D2MonStatsInitStrc
{
    int nMinHP;                                      // +0x00
    int nMaxHP;                                      // +0x04
    int nOthers[12];                                 // +0x08
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int sub_000000014055A510(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014055A510
void sub_000000014055EDB0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014055EDB0
void SKILLS_RelocateRevivedTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel);   // 0x000000014055F8E0
// iblis: differs D2R passes the skill level as a fifth argument (the relocation does not read it)
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
void sub_00000001403A26C0(unsigned char nDataSet, int nClassId, int bExpansion, int nDifficulty, int nLevel, int nFlag, D2MonStatsInitStrc* pMonStatsInit, int nArg8);   // 0x00000001403A26C0
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
int sub_000000014044A0B0(int nValue, int nMultiplier, int nDivisor);   // 0x000000014044A0B0
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
void sub_000000014055EF80(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, int nSkillId, int nSkillLevel, int nCastId, int nArg);   // 0x000000014055EF80
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_00000001404A5800(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerId, int nOwnerType, int bFlag1, int bFlag2);   // 0x00000001404A5800
void sub_00000001405971B0(D2UnitStrc* pMonster, D2UnitStrc* pLinked);   // 0x00000001405971B0
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nFrame, int nArg5, int nArg6, int nArg7);   // 0x000000014048B720
void SUNIT_SetAlignment(D2UnitStrc* pUnit, unsigned char nAlignNew, int bUpdate);   // 0x000000014048E600
void sub_00000001405449A0(D2UnitStrc* pUnit);   // 0x00000001405449A0
void sub_000000014034E190(D2UnitStrc* pUnit, unsigned int nFlag, int bSet);   // 0x000000014034E190
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void sub_00000001404995E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUMod, int bUnique);   // 0x00000001404995E0
void sub_00000001404FEB00_Spawn(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, int nPetType, int nPetMax);   // 0x00000001404FEB00
// iblis: differs (game, owner, pet, pet type, pet max): the verified definition reads only the pointers
int sub_000000014034B8B0(D2UnitStrc* pUnit);   // 0x000000014034B8B0
void sub_000000014058D950(D2GameStrc* pGame, D2UnitStrc* pPet, int nArg, int nNodeIndex);   // 0x000000014058D950
void sub_00000001403429B0(D2UnitStrc* pUnit);   // 0x00000001403429B0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

static void SKILLS_InitializeRevivedMonster(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pMonster, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (nSkillId)
    {
        const int nOwnerType = UNITS_GetUnitType(pUnit);
#line 2127 "D2Game\\src\\Skills\\SkillNec.cpp"
        const int nOwnerId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
        sub_00000001404A5800(pGame, pMonster, nOwnerId, nOwnerType, 0, 0);
        sub_00000001405971B0(pMonster, pUnit);
        EVENT_DeleteEvent(pGame, pMonster, 2, 0);
        EVENT_SetEvent(pGame, pMonster, 2, pGame->dwGameFrame + 15, 0, 0, 0);
        SUNIT_SetAlignment(pMonster, 2, 0);
        sub_00000001405449A0(pMonster);
        sub_000000014034E190(pMonster, 0x80000000u, 1);
        STATES_ToggleState(pMonster, 96, 1);

        const int nDuration = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
        if (nDuration > 0)
        {
            sub_00000001404995E0(pGame, pMonster, 21, 0);
            EVENT_SetEvent(pGame, pMonster, 7, nDuration + pGame->dwGameFrame, 21, 0, 0);
        }
    }
}

// 0x000000014055E7E0
int SKILLS_SrvDo058_Revive(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!nSkillId)
    {
        return 0;
    }

    unsigned char nPetType = pSkillsTxtRecord->nPetType;
#line 2160 "D2Game\\src\\Skills\\SkillNec.cpp"
    D2_ASSERT(pSkillsTxtRecord->nPetType >= 0 && pSkillsTxtRecord->nPetType < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nPetTypeTxtRecordCount));
    if (nPetType >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nPetTypeTxtRecordCount))
    {
        nPetType = 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    if (!sub_000000014055A510(pGame, pUnit, pTarget))
    {
        return 0;
    }

    sub_000000014055EDB0(pGame, pUnit, nSkillId, nSkillLevel);
    SKILLS_RelocateRevivedTarget(pGame, pUnit, pTarget, nSkillId, nSkillLevel);

    const int bExpansion = pGame->nGameType || pGame->nField108;
    D2MonStatsInitStrc tMonStatsInit = {};
    const int nLevel = STATLIST_UnitGetStatValue(pTarget, 12, 0);
    const int nDifficulty = pGame->nDifficulty;
#line 2187 "D2Game\\src\\Skills\\SkillNec.cpp"
    const int nClassId = UNITS_GetUnitClassId(pTarget, __FILE__, __LINE__);
    sub_00000001403A26C0(pGame->nDataSet, nClassId, bExpansion, nDifficulty, nLevel, 1, &tMonStatsInit, 0);
    const int nRoll = SEED_RollLimitedRandomNumber(UNITS_GetSeed(pTarget), tMonStatsInit.nMaxHP - tMonStatsInit.nMinHP + 1) << 8;
    int nNewHp = tMonStatsInit.nMinHP << 8;
    nNewHp += nRoll;
    STATLIST_SetUnitStat(pTarget, 7, nNewHp, 0);
    STATLIST_SetUnitStat(pTarget, 6, nNewHp, 0);

    const int nUnitLevel = STATLIST_UnitGetStatValue(pUnit, 12, 0);
    const int nTargetLevel = STATLIST_UnitGetStatValue(pTarget, 12, 0);
    if (nTargetLevel && nUnitLevel < nTargetLevel)
    {
        int nHitpoints = sub_000000014044A0B0(nNewHp, nUnitLevel, nTargetLevel);
        if (nHitpoints < 1)
        {
            nHitpoints = 1;
        }

        STATLIST_SetUnitStat(pTarget, 7, nHitpoints, 0);
        STATLIST_SetUnitStat(pTarget, 6, nHitpoints, 0);
        STATLIST_SetUnitStat(pTarget, 12, nUnitLevel, 0);
    }

    sub_000000014055EF80(pGame, pUnit, pTarget, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0);
    SKILLS_InitializeRevivedMonster(pGame, pUnit, pTarget, nSkillId, nSkillLevel);
    sub_00000001404FEB00_Spawn(pGame, pUnit, pTarget, nPetType, sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwPetMax, nSkillId, nSkillLevel));
    sub_000000014058D950(pGame, pTarget, 0, sub_000000014034B8B0(pUnit));
    sub_00000001403429B0(pTarget);
    return 1;
}
