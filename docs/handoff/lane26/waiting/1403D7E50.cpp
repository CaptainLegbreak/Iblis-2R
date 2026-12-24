#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2PathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nY;                      // 0x06
    char unk0x08[0x10 - 0x08];
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};
struct StatList;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x28 - 0x08];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x030[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x038
    char unk0x040[0x88 - 0x40];
    StatList* stats;              // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x16C - 0x107];
    int nSkillUseCounter;                   // 0x16C
};
struct D2DifficultyLevelsTxt
{
    char unk0x00[0x60];
    int nMonsterCEDamagePercent;            // 0x60
    int nMonsterFireEnchantExplosionDamagePercent; // 0x64
    char unk0x68[0x84 - 0x68];
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1518];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt; // 0x1518
    int nDifficultyLevelsTxtRecordCount;    // 0x1520
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct D2MonStatsInitStrc
{
    int nMinHP;                             // 0x00
    int nMaxHP;                             // 0x04
    int nAC;                                // 0x08
    int nTH;                                // 0x0C
    int nExp;                               // 0x10
    int nA1MinD;                            // 0x14
    int nA1MaxD;                            // 0x18
    int nA2MinD;                            // 0x1C
    int nA2MaxD;                            // 0x20
    int nS1MinD;                            // 0x24
    int nS1MaxD;                            // 0x28
    int nElMinD;                            // 0x2C
    int nElMaxD;                            // 0x30
    int nElDur;                             // 0x34
};
struct StatRecord;
struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nFirst;                   // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* stats, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
void sub_0000000140269640(unsigned char nVersion, int nClassId, int nGameType, int nDifficulty, int nLevel, int nFlags, D2MonStatsInitStrc* pStats, int a8);   // 0x0000000140269640
D2UnitStrc* sub_0000000140363A40(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nX, int nY, int nTargetX, int nTargetY, int nFlags);   // 0x0000000140363A40

struct Block_140377340
{
    char aHeader[0x14];      // 0x00
    Style_140377340 tStyle;  // 0x14
    char aRest[0x3C - 0x1C]; // 0x1C (0x3C bytes in all)
};

struct Data_140377340
{
    char pad0[0x30];
    unsigned char nFlags;    // 0x30
    char pad31[0x78 - 0x31];
    Block_140377340 tBlock;  // 0x78
};

struct Unit_140377340
{
    int nType;               // 0x00
    char pad4[0x10 - 4];
    Data_140377340* pData;   // 0x10
};

struct Defaults_140377340
{
    char pad0[0x101];
    unsigned char nThird;    // 0x101
    char pad102[0x104 - 0x102];
    unsigned char nFirst;    // 0x104
    char pad105;
    unsigned char nSecond;   // 0x106
    char pad107;
    int nValue;              // 0x108
};

// The style for a unit, with its body because the caller uses the registers it leaves alone: a type-1 unit whose data has
// flag 4 set uses its own, everything else the defaults.
// 0x0000000140377340
static __declspec(noinline) Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnitArg)
{
    Defaults_140377340* pDefaults = (Defaults_140377340*)pGame;
    Unit_140377340* pUnit = (Unit_140377340*)pUnitArg;
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}

struct DamageCallbackStorage;
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};

struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140B3AC60

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    void Reset();

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            Reset();
        }
    }
};

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0*);   // 0x000000014005EF70
inline void DamageCallbackStorage::Reset()
{
    sub_000000014005EF70((Tagged14005F1C0*)this);
}

struct DamageListEntry { int words[3]; };

struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    long long nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList()
        : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
            pData = nullptr;
        }
    }
};

struct D2DamageStrc
{
    union
    {
        struct
        {
            unsigned int dwHitFlags;                 // +0x00
            unsigned short wResultFlags;             // +0x04
            unsigned short wExtra;                   // +0x06
            int _unk0x08[4];
            int nTickCount;                          // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
            int dwEnDmgPct;                          // +0x1C
            int dwFireDamage;                        // +0x20
            int _unk24[4];
            int dwColdDamage;                        // +0x34
            int _unk38[2];
        };
        int aHead[0x10] = {};
    };
    DamageList damageList;                           // +0x40
    union
    {
        struct
        {
            int dwColdLen;
            int dwFrzLen;
            int _unk0x120[9];
            int nEffectParam;                        // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
            bool bEffectEnabled;                     // +0x148
            unsigned char nConvType;                 // +0x149
            int dwConvPct;                           // +0x14C
            int _unk0x150[2];
        };
        int aTail[0x10] = {};
    };
    DamageCallbackStorage callback;                  // +0x158

    D2DamageStrc() = default;
    __forceinline ~D2DamageStrc() {}
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

// Its arguments 6 to 8 are never read there; the original's values aren't known, so 0 stands for them.
void sub_0000000140351370(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRadius, D2DamageStrc* pDamage, int a7, int a8, int a9, int nFlags);   // 0x0000000140351370

union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};

__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}

__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    unsigned int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    return nClassId;
}

inline int STATLIST_GetUnitStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, (nStat << 16) + nLayer, pRecord);
}

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->nStaticX;
    }
    if (pUnit->pPath)
        return pUnit->pPath->nX;
    return 0;
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->nStaticY;
    }
    if (pUnit->pPath)
        return pUnit->pPath->nY;
    return 0;
}

inline unsigned int GAME_GetNextCastId(D2GameStrc* pGame)
{
    if (!pGame)
        return -1;
    const int nCastId = pGame->nSkillUseCounter == 0x7FFFFFFE ? 1 : pGame->nSkillUseCounter + 1;
    pGame->nSkillUseCounter = nCastId;
    return nCastId;
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

__forceinline D2DifficultyLevelsTxt* DATATBLS_GetDifficultyLevelsTxtRecord(unsigned char nVersion, int nDifficulty)
{
    D2DataTablesStrc* pTables = GetTables(nVersion);
    const int nIndex = nDifficulty > 0 ? nDifficulty : 0;
    const int nLast = pTables->nDifficultyLevelsTxtRecordCount - 1;
    return &pTables->pDifficultyLevelsTxt[nIndex < nLast ? nIndex : nLast];
}

__forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return static_cast<int>(static_cast<long long>(nMultiplier) * nValue / nDivisor);
        return nMultiplier * (nValue / nDivisor);
    }
    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return static_cast<int>(static_cast<long long>(nMultiplier) * nValue / nDivisor);
        return nValue * (nMultiplier / nDivisor);
    }
    return nMultiplier * nValue / nDivisor;
}

// A unique monster modifier (corpse explosion): throws an explosion missile and damages everything near the monster with a share
// of its largest life for its level, by the difficulty's two explosion percentages.
// 0x00000001403DB6C0
void sub_00000001403DB6C0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUMod, int bUnique)
{
    const int nX = UNITS_GetX(pUnit);
    const int nY = UNITS_GetY(pUnit);
    D2UnitStrc* pMissile = sub_0000000140363A40(pGame, 117, pUnit, 0, 1, GAME_GetNextCastId(pGame), 0, 0, nX, nY, 1);
    if (!pMissile)
        return;

    const Style_140377340 tStyle = sub_0000000140377340(pGame, pUnit);
    const int nGameType = tStyle.nThird || tStyle.nValue ? 1 : 0;
    D2MonStatsInitStrc tStats = {};
    const int nLevel = STATLIST_GetUnitStat(pUnit, 12, 0);
    const int nDifficulty = tStyle.nFirst;
    sub_0000000140269640(pGame->nItemsTxtVersion, pUnit->dwClassId, nGameType, nDifficulty, nLevel, 1, &tStats, 0);

    D2DifficultyLevelsTxt* pDifficulty = DATATBLS_GetDifficultyLevelsTxtRecord(pGame->nItemsTxtVersion, nDifficulty);
    if (!pDifficulty)
        return;
    int nMaxDamage = DATATBLS_ApplyRatio(tStats.nMaxHP, pDifficulty->nMonsterCEDamagePercent, 100);
    nMaxDamage = DATATBLS_ApplyRatio(nMaxDamage, pDifficulty->nMonsterFireEnchantExplosionDamagePercent, 100);
    const int nMinDamage = DATATBLS_ApplyRatio(nMaxDamage, 60, 100);
    const int nDamage = SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), nMaxDamage - nMinDamage) + nMinDamage;
    D2DamageStrc tDamage;
    tDamage.nTickCount = nDamage << 6;
    tDamage.dwFireDamage = nDamage << 6;
    // 0x140351370 never reads its seventh to ninth arguments; the values the original passed are not known
    sub_0000000140351370(pGame, pMissile, nX, nY, nDifficulty + 4, &tDamage, 0, 0, 0, 0x581);
}
