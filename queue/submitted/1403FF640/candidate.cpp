// iblis: std:c++17
#include "D2Assert.h"
// 0x140400150's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140400150 {
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
    float fDelay;                    // 0x24
    char unk0x28[0x40];
    D2StatListStrc* pNext;                  // 0x68
    char unk0x70[0x60];
    D2StatListStrc* pFirstList;             // 0xD0
    D2StatListStrc* pSecondList;            // 0xD8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x8];
    int mode;                         // 0x00C
    char unk0x10[0x114];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;                  // 0x128
    char unk0x12C[0x91];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2SkillsTxt
{
    char unk0x000[0x74];
    short wAuraStat;                        // 0x074
    char unk0x76[0xA];
    unsigned int dwAuraLenCalc;             // 0x080
    char unk0x84[0x1AB];
    unsigned char n22F;                 // 0x22F
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char version, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
struct StatList;
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
struct Unit14020F2F0;
void Gfx(Unit14020F2F0* pUnit, int nState);   // 0x0000000140255720
void EVENT_ScheduleTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
struct List;
void STATLIST_FreeStatList(unsigned char nVersion, List* pStatList);   // 0x000000014020D610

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

inline unsigned char UNITS_GetItemsTxtVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

inline void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame)
{
    if (!pStatList)
        return;
    if (nExpireFrame > 0)
        pStatList->dwFlags |= 2;
    pStatList->fDelay = static_cast<float>(nExpireFrame);
}

// What the skill's code keeps by reference for the step below.
struct SkillChargeStep
{
    D2UnitStrc*& pUnit;                     // 0x00
    D2GameStrc*& pGame;                     // 0x08
    int& nSkillId;                          // 0x10
    int& n22F;                          // 0x18
    bool& bRenewOnly;                       // 0x20
    D2SkillsTxt*& pSkillsTxt;               // 0x28
    D2StatListStrc*& pStatList;             // 0x30
    bool& bUsed;                            // 0x38
    short& nState;                          // 0x40
    int& nCalcSkillId;                      // 0x48
    int& nSkillLevel;                       // 0x50
};

// Takes a skill's cost from the charges that a state on the unit holds: it shows what is left, or ends the state.
// 0x0000000140400150
static __declspec(noinline) void sub_0000000140400150(SkillChargeStep* pStep)
{
    if (SUNIT_IsDead(pStep->pUnit))
        return;
    D2SkillsTxt* pUsedSkillsTxt = reinterpret_cast<D2SkillsTxt*>(sub_0000000140067390(pStep->pGame->nItemsTxtVersion, pStep->nSkillId));
    pStep->n22F -= !pStep->bRenewOnly && pUsedSkillsTxt ? pUsedSkillsTxt->n22F : 0;
    if (pStep->n22F > 0 && pStep->pSkillsTxt)
    {
        pStep->bUsed = true;
        if (pStep->pStatList)
            STATLIST_SetStatValue(pStep->pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStep->pStatList), pStep->pSkillsTxt->wAuraStat, pStep->n22F, 0);
        sub_00000001402554A0(pStep->pUnit, pStep->nState, 1);
        Gfx(reinterpret_cast<Unit14020F2F0*>(pStep->pUnit), pStep->nState);
        if (pStep->bRenewOnly)
        {
            const int nLength = sub_000000014028D240(pStep->pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pStep->pUnit), pStep->pSkillsTxt->dwAuraLenCalc, pStep->nCalcSkillId, pStep->nSkillLevel);
            const int nExpireFrame = pStep->pGame->dwGameFrame + nLength;
            STATLIST_SetExpireFrame(pStep->pStatList, nExpireFrame);
            EVENT_ScheduleTimer(pStep->pGame, pStep->pUnit, 12, nExpireFrame, nullptr, 0, 0, 0);
        }
    }
    else
    {
        D2StatListStrc* pStatList = pStep->pStatList;
        sub_000000014020D2B0(UNITS_GetItemsTxtVersion(pStep->pUnit), reinterpret_cast<void*>(pStatList));
        if (pStep->pStatList && pStep->pStatList->dwFlags >= 0)
            STATLIST_FreeStatList(pStep->pGame->nItemsTxtVersion, reinterpret_cast<List*>(pStep->pStatList));
    }
}
}
#include "D2Assert.h"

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
    char unk0x20[0xB10 - 0x40];
    int aStateBits[1];                      // 0xAF0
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
    char unk0x14[0x2c];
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
    char unk0x0000[0x298];
    unsigned long long nStatesTxtRecordCount; // 0x298
    char unk0x02A0[0x50];
    int* pProgressiveStateMask;             // 0x2F0
    char unk0x02F8[0x128];
    D2StateIdVector tProgressiveStates;     // 0x420
    char unk0x0430[0xE30];
    int nItemStatCostTxtRecordCount;        // 0x1260
    char unk0x1264[0x27C];
    int* pLimit_1500;                       // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
typedef void (*SkillFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);
extern SkillFunction g_0000000141572B90[191];   // 0x0000000141572B90

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Game_14024AAB0;
struct Entry_14024AAB0;
struct StatList;
struct StatRecord;
struct Unit14020F2F0;
struct SkillChargeStep;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
D2StatListStrc* sub_000000014020EC20(D2UnitStrc* pUnit, int nState);   // 0x000000014020EC20
// iblis: differs the same object under the type this unit uses
int* sub_000000014020F2F0(Unit14020F2F0* pUnit);   // 0x000000014020F2F0
int SKILLS_GetBonusSkillLevel(Game_14024AAB0* pUnit, Entry_14024AAB0* pSkill, int nFlags);   // 0x000000014024B130
unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nState);   // 0x0000000140255660
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
void sub_000000014036F000(D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nSkill, unsigned short nLevel, int nSeed, int nArg6, unsigned char nCharges);   // 0x000000014036F000
__forceinline void call_140400150(SkillChargeStep* a0) { callee_140400150::sub_0000000140400150((callee_140400150::SkillChargeStep*)a0); }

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

struct ExperienceRow
{
    int aMaxLevels[9];                      // 0x00
};
struct ExperienceTable
{
    ExperienceRow* pRows;                   // 0x00
    unsigned long long nRows;               // 0x08
    __forceinline ExperienceRow& operator[](unsigned long long n) { return pRows[n]; }
};
__forceinline int DATATBLS_GetMaxLevel(unsigned char nVersion, int nClass)
{
    if (nClass < 0 || nClass >= 8)
        nClass = 0;
    ExperienceTable* pTable = reinterpret_cast<ExperienceTable*>(&DATATBLS_GetDataTables(nVersion)->pLimit_1500);
    return (*pTable)[0].aMaxLevels[nClass];
}
inline unsigned char UNITS_GetVersion2(D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->nItemsTxtVersion; }
#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))
inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel += SKILLS_GetBonusSkillLevel(reinterpret_cast<Game_14024AAB0*>(pUnit), reinterpret_cast<Entry_14024AAB0*>(pSkill), 0);
    return D2_MIN(D2_MAX(nLevel, 0), DATATBLS_GetMaxLevel(UNITS_GetVersion2(pUnit), 0));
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
    sub_000000014032D070(pGame, pUnit);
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
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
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
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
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
inline bool STATES_ClearMaskWord(D2UnitStrc* pUnit, int* pUpdated, int* const& pStates, const int* pMask, int& i)
{
    if (i >= static_cast<int>((DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount + 31) / 32))
        return false;
    pUpdated[i] |= pStates[i] & pMask[i];
    pStates[i] &= ~pMask[i];
    ++i;
    return true;
}
inline void STATES_ClearByMask(D2UnitStrc* pUnit, const int* pMask)
{
    int* pUpdated = sub_000000014020F2F0(reinterpret_cast<Unit14020F2F0*>(pUnit));
    int* pStates = STATLIST_GetStateBits(pUnit);
    if (!pUpdated || !pStates)
        return;
    int i = 0;
    while (STATES_ClearMaskWord(pUnit, pUpdated, pStates, pMask, i))
    {
    }
    sub_0000000140262540(pUnit);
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
        call_140400150(&tStep);
    }
};

// Lets go of the charges a finishing move finds on its user: every charge-up state runs its skill's functions on the target.
// 0x00000001403FF640
void sub_00000001403FF640(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, D2DamageStrc* pDamage)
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
        if (!sub_0000000140255660(pUnit, nState))
            continue;
        D2StatListStrc* pStatList = sub_000000014020EC20(pUnit, nState);
        if (!pStatList)
            continue;
        int nStateSkillId = STATLIST_GetBaseStatValue(pGame->nItemsTxtVersion, pStatList, 350, 0);
        int nSkillLevel;
        SkillChargeGuard tGuard = { { pUnit, pGame, nSkillId, nCharges, bRenewOnly, pSkillsTxt, pStatList, bUsed, nState, nStateSkillId, nSkillLevel }, true };
        pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nStateSkillId);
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
                    if (g_0000000141572B90[pSkillsTxt->wPrgFunc[i]])
                    {
                        UNITS_SetOwnerGUID(pUnit, GAME_GetNextCastId(pGame));
                        g_0000000141572B90[pSkillsTxt->wPrgFunc[i]](pGame, pUnit, nStateSkillId, nSkillLevel);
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
            if (pSkillsTxt->wPrgFunc[nCharges - 1] > 0 && pSkillsTxt->wPrgFunc[nCharges - 1] < 191 && g_0000000141572B90[pSkillsTxt->wPrgFunc[nCharges - 1]])
            {
                UNITS_SetOwnerGUID(pUnit, GAME_GetNextCastId(pGame));
                g_0000000141572B90[pSkillsTxt->wPrgFunc[nCharges - 1]](pGame, pUnit, nStateSkillId, nSkillLevel);
            }
            sub_000000014036F000(pUnit, pTarget, static_cast<unsigned short>(nStateSkillId), static_cast<unsigned short>(nSkillLevel), nSeed, 0, static_cast<unsigned char>(nCharges));
        }
        UNITS_SetOwnerGUID(pUnit, nCastId);
    }
    if (!SUNIT_IsDead(pUnit) && !bUsed)
        STATES_ClearByMask(pUnit, DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->pProgressiveStateMask);
}
