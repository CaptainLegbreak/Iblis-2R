// iblis: std:c++17
#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x65];
    int nSkillUseCounter;                   // 0x16C
};
struct D2DamageStrc
{
    unsigned int dwHitFlags;                // 0x00
    unsigned short wResultFlags;            // 0x04
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0xB10];
    int aStateBits[1];                      // 0xB30
};
struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    int nSkillMode;                         // 0x10
    char unk0x14[0x24];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char unk0x48[0x4];
    int bExcludeFromHighest;                // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x8];
    int mode;                               // 0x00C
    char unk0x10[0x18];
    D2SeedStrc tSeed;                       // 0x028
    char unk0x30[0x8];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    unsigned int dwOwnerGUID;               // 0x12C
    char unk0x130[0x8D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_1401B7560
{
    char unk0x00[0x24];
    unsigned int dwFlags;                   // 0x24
    char unk0x28[0x28];
    short wPrgFunc[3];                      // 0x50
    char unk0x56[0x1E];
    short wAuraStat[6];                     // 0x74
};
struct D2StateIdVector
{
    short* pData;                           // 0x00
    unsigned long long nSize;               // 0x08

    short* begin() const { return pData; }
    short* end() const { return pData + nSize; }
};
struct D2DataTablesStrc
{
    char unk0x0000[0x2D0];
    unsigned long long nStatesTxtRecordCount; // 0x2D0
    char unk0x02D8[0x50];
    int* pProgressiveStateMask;             // 0x328
    char unk0x0330[0x128];
    D2StateIdVector tProgressiveStates;     // 0x458
    char unk0x0468[0xE30];
    int nItemStatCostTxtRecordCount;        // 0x1298
    char unk0x129C[0x264];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
typedef void (*SkillFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);
extern SkillFunction g_000000014164C9F0[191];   // 0x000000014164C9F0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Game_140291B00;
struct Entry_140291B00;
struct StatList;
struct StatRecord;
struct Unit140255130;
struct SkillChargeStep;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
D2StatListStrc* sub_0000000140254A60(D2UnitStrc* pUnit, int nState);   // 0x0000000140254A60
int* sub_0000000140255130(Unit140255130* pUnit);   // 0x0000000140255130
int sub_0000000140292180(Game_140291B00* pUnit, Entry_140291B00* pSkill, int nFlags);   // 0x0000000140292180
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
void sub_00000001403BAD30(D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nSkill, unsigned short nLevel, int nSeed, int nArg6, unsigned char nCharges);   // 0x00000001403BAD30
void sub_000000014044B760(SkillChargeStep* pStep);   // 0x000000014044B760

// The helpers defined inline have no call here: the link inlined them.
inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, int nSkillId)
{
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pHighestLevelSkill = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->bExcludeFromHighest == 0)
        {
            if (!pHighestLevelSkill)
                pHighestLevelSkill = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pHighestLevelSkill = pSkill;
            else if (pHighestLevelSkill->nOwnerGUID != -1 && pSkill->nSkillLevel > pHighestLevelSkill->nSkillLevel)
                pHighestLevelSkill = pSkill;
        }
    }
    return pHighestLevelSkill;
}

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    nLevel = nLevel > 0 ? nLevel : 0;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel += sub_0000000140292180(reinterpret_cast<Game_140291B00*>(pUnit), reinterpret_cast<Entry_140291B00*>(pSkill), 0);
    if (nLevel >= *DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->pLimit_1500)
        nLevel = *DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->pLimit_1500;
    return nLevel;
}

inline bool SUNIT_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return true;
    if (pUnit->dwFlagEx & 0x10000)
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline int STATLIST_GetBaseStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline void STATLIST_SetStat(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, int nValue, unsigned short nLayer)
{
    if (pStatList)
        STATLIST_SetStatValue(nVersion, reinterpret_cast<StatList*>(pStatList), nStat, nValue, nLayer);
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}

union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}

// The next number a seed gives, and the seed put back after it.
inline unsigned int SEED_Peek(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline unsigned int GAME_GetNextCastId(D2GameStrc* pGame)
{
    if (!pGame)
        return 0xFFFFFFFF;
    const int nCastId = pGame->nSkillUseCounter == 0x7FFFFFFE ? 1 : pGame->nSkillUseCounter + 1;
    pGame->nSkillUseCounter = nCastId;
    return nCastId;
}

inline unsigned int UNITS_GetOwnerGUID(D2UnitStrc* pUnit)
{
    unsigned int nCastId = -1;
    if (pUnit)
        nCastId = pUnit->dwOwnerGUID;
    return nCastId;
}

inline void UNITS_SetOwnerGUID(D2UnitStrc* pUnit, int nCastId)
{
    if (pUnit)
        pUnit->dwOwnerGUID = nCastId;
}

inline int* STATLIST_GetStateBits(D2UnitStrc* pUnit)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return nullptr;
    if (pStatList->dwFlags >= 0)
        return nullptr;
    return pStatList->aStateBits;
}

// One step of the mask, as long as there is one.
inline bool STATES_ClearMaskWord(D2UnitStrc* pUnit, int* pUpdated, int* pStates, const int* pMask, int& i)
{
    if (i >= static_cast<int>((DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount + 31) / 32))
        return false;
    pUpdated[i] |= pStates[i] & pMask[i];
    pStates[i] &= ~pMask[i];
    ++i;
    return true;
}

// Takes the states of a mask off a unit, and marks them as changed.
inline void STATES_ClearByMask(D2UnitStrc* pUnit, const int* pMask)
{
    int* pUpdated = sub_0000000140255130(reinterpret_cast<Unit140255130*>(pUnit));
    int* pStates = STATLIST_GetStateBits(pUnit);
    if (!pUpdated || !pStates)
        return;
    int i = 0;
    while (STATES_ClearMaskWord(pUnit, pUpdated, pStates, pMask, i))
    {
    }
    sub_00000001402AA2B0(pUnit);
}

inline const int& Max(const int& a, const int& b)
{
    if (a > b)
        return a;
    return b;
}

inline const int& Min(const int& a, const int& b)
{
    if (a < b)
        return a;
    return b;
}

// What the code below keeps by reference for the step at the end of each state.
struct SkillChargeStep
{
    D2UnitStrc*& pUnit;                     // 0x00
    D2GameStrc*& pGame;                     // 0x08
    int& nSkillId;                          // 0x10
    int& nCharges;                          // 0x18
    bool& bRenewOnly;                       // 0x20
    Record_1401B7560*& pSkillsTxt;          // 0x28
    D2StatListStrc*& pStatList;             // 0x30
    bool& bUsed;                            // 0x38
    short& nState;                          // 0x40
    int& nStateSkillId;                     // 0x48
    int& nSkillLevel;                       // 0x50
};
struct SkillChargeGuard
{
    SkillChargeStep tStep;                  // 0x00
    bool bActive;                           // 0x58

    __forceinline ~SkillChargeGuard()
    {
        sub_000000014044B760(&tStep);
    }
};

// Lets go of the charges a finishing move finds on its user: every charge-up state runs its skill's functions on the target.
// 0x000000014044AC50
void sub_000000014044AC50(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, D2DamageStrc* pDamage)
{
    if (!pDamage || !(pDamage->wResultFlags & 1))
        return;
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return;
    bool bUsed = false;
    bool bRenewOnly = false;
    const int nChance = STATLIST_UnitGetStatValue(pUnit, 200, 0);
    if (nChance)
        bRenewOnly = static_cast<int>(SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), 100)) < nChance;
    const D2StateIdVector& tStates = DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->tProgressiveStates;
    for (short nState : tStates)
    {
        int nCharges = 0;
        Record_1401B7560* pSkillsTxt = nullptr;
        if (!sub_000000014029D380(pUnit, nState))
            continue;
        D2StatListStrc* pStatList = sub_0000000140254A60(pUnit, nState);
        if (!pStatList)
            continue;
        int nStateSkillId = STATLIST_GetBaseStatValue(pGame->nItemsTxtVersion, pStatList, 350, 0);
        int nSkillLevel;
        SkillChargeGuard tGuard = { { pUnit, pGame, nSkillId, nCharges, bRenewOnly, pSkillsTxt, pStatList, bUsed, nState, nStateSkillId, nSkillLevel }, true };
        pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nStateSkillId);
        if (!pSkillsTxt)
            continue;
        nSkillLevel = STATLIST_GetBaseStatValue(pGame->nItemsTxtVersion, pStatList, 351, 0);
        D2_ASSERT(pUnit);
        const int nUnitLevel = SKILLS_GetSkillLevel(pUnit, SKILLS_GetHighestLevelSkillFromSkillId(pUnit, nStateSkillId), 1);
        if (nUnitLevel > nSkillLevel)
            nSkillLevel = nUnitLevel;
        if (nSkillLevel <= 0)
            continue;
        const short nStat = pSkillsTxt->wAuraStat[0];
        if (nStat < 0 || nStat >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nItemStatCostTxtRecordCount)
            continue;
        const int nValue = STATLIST_GetBaseStatValue(pGame->nItemsTxtVersion, pStatList, nStat, 0);
        const int nAtLeast = nValue > 1 ? nValue : 1;
        if (nAtLeast < 3)
            nCharges = nAtLeast;
        else
            nCharges = 3;
        D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
        const D2SeedStrc tSaved = { pSeed->nLowSeed, pSeed->nHighSeed };
        const unsigned int nSeed = SEED_Peek(pSeed);
        pSeed = UNITS_GetSeed(pUnit);
        pSeed->nLowSeed = tSaved.nLowSeed;
        pSeed->nHighSeed = tSaved.nHighSeed;
        const unsigned int nCastId = UNITS_GetOwnerGUID(pUnit);
        if (pSkillsTxt->dwFlags & 0x80)
        {
            for (int i = 0; i < nCharges - 1; ++i)
            {
                if (pSkillsTxt->wPrgFunc[i] > 0 && pSkillsTxt->wPrgFunc[i] < 191)
                {
                    STATLIST_SetStat(pGame->nItemsTxtVersion, pStatList, pSkillsTxt->wAuraStat[0], i + 1, 0);
                    if (g_000000014164C9F0[pSkillsTxt->wPrgFunc[i]])
                    {
                        UNITS_SetOwnerGUID(pUnit, GAME_GetNextCastId(pGame));
                        g_000000014164C9F0[pSkillsTxt->wPrgFunc[i]](pGame, pUnit, nStateSkillId, nSkillLevel);
                        if (SUNIT_IsDead(pUnit))
                            break;
                    }
                }
            }
            if (!SUNIT_IsDead(pUnit))
                STATLIST_SetStat(pGame->nItemsTxtVersion, pStatList, pSkillsTxt->wAuraStat[0], nCharges, 0);
        }
        if (!SUNIT_IsDead(pUnit))
        {
            if (pSkillsTxt->wPrgFunc[nCharges - 1] > 0 && pSkillsTxt->wPrgFunc[nCharges - 1] < 191 && g_000000014164C9F0[pSkillsTxt->wPrgFunc[nCharges - 1]])
            {
                UNITS_SetOwnerGUID(pUnit, GAME_GetNextCastId(pGame));
                g_000000014164C9F0[pSkillsTxt->wPrgFunc[nCharges - 1]](pGame, pUnit, nStateSkillId, nSkillLevel);
            }
            sub_00000001403BAD30(pUnit, pTarget, static_cast<unsigned short>(nStateSkillId), static_cast<unsigned short>(nSkillLevel), nSeed, 0, static_cast<unsigned char>(nCharges));
        }
        UNITS_SetOwnerGUID(pUnit, nCastId);
    }
    if (!SUNIT_IsDead(pUnit) && !bUsed)
        STATES_ClearByMask(pUnit, DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->pProgressiveStateMask);
}
