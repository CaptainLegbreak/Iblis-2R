#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x28 - 0x08];
    D2SeedStrc pSeed;                       // 0x028
};
struct D2MonUModTxt
{
    char unk0x00[0x08];
    unsigned char bChampion;                // 0x08
    char unk0x09[0x0E - 0x09];
    short nPick[3];                         // 0x0E
    short nUniquePick[3];                   // 0x14
    char unk0x1A[0x1C - 0x1A];
    int nConstant;                          // 0x1C
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1468];
    D2MonUModTxt* pMonUModTxt;              // 0x1468
    unsigned long long nMonUModTxtRecordCount; // 0x1470
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nFirst;                   // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};

// The hash map from a modifier's id to what is added to its pick weight.
struct Node_1403D3A30
{
    Node_1403D3A30* pNext;                  // 0x00
    unsigned char nKey;                     // 0x08
    char unk0x09[3];
    int nValue;                             // 0x0C
};
struct Map_1403D3A30
{
    unsigned long long nBuckets;            // 0x00
    Node_1403D3A30** pBuckets;              // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1403D3A30* Find(const unsigned char& nKey) const
    {
        if (!pBuckets)
            return nullptr;
        Node_1403D3A30** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1403D3A30* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};
struct UModChoice
{
    int nUMod;                              // 0x00
    int nWeight;                            // 0x04
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

int sub_00000001403D3470(D2UnitStrc* pUnit, const D2MonUModTxt* pRecord, int bIgnoreLevel);   // 0x00000001403D3470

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

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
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

// Picks a random modifier for a unique monster that it doesn't have yet: the weight of each allowed one is its pick weight
// for the difficulty plus what the map adds for it. The map can also rule one out (the lowest int) or force it (the
// highest). Returns 0 when nothing can be picked.
// 0x00000001403D3CF0
unsigned char sub_00000001403D3CF0(D2GameStrc* pGame, D2UnitStrc* pUnit, const bool* pUsed, const Map_1403D3A30* pBonus, bool* pbForced)
{
    if (!pGame)
        return 0;
    *pbForced = false;
    const Style_140377340 tStyle = sub_0000000140377340(pGame, pUnit);
    const unsigned char nDifficulty = tStyle.nFirst;
    if (nDifficulty >= 3)
        return 0;
    const int bIgnoreLevel = tStyle.nSecond != 1;
    int nChoices = 0;
    int nTotal = 0;
    D2DataTablesStrc* pTables = GetTables(pGame->nItemsTxtVersion);
    UModChoice aChoices[256];
    const unsigned long long nRecords = pTables->nMonUModTxtRecordCount;
    const D2MonUModTxt* pRecord = !nRecords ? nullptr : pTables->pMonUModTxt;
    for (int i = 0; i < static_cast<int>(nRecords); ++i, ++pRecord)
    {
        if (pRecord->bChampion)
            continue;
        const unsigned char nUMod = static_cast<unsigned char>(i);
        bool bForced = false;
        int nWeight = pRecord->nUniquePick[nDifficulty];
        const Node_1403D3A30* pNode = pBonus->Find(nUMod);
        if (pNode)
        {
            if (pNode->nValue == static_cast<int>(0x80000000))
                continue;
            if (pNode->nValue == 0x7FFFFFFF)
            {
                bForced = true;
                nWeight = 1;
            }
            else
            {
                nWeight += pNode->nValue;
            }
        }
        if (nWeight > 0 && sub_00000001403D3470(pUnit, pRecord, bIgnoreLevel) && !pUsed[static_cast<unsigned int>(i)])
        {
            if (bForced)
                return static_cast<unsigned char>(i);
            aChoices[nChoices].nUMod = i;
            aChoices[nChoices].nWeight = nWeight;
            nTotal += aChoices[nChoices].nWeight;
            if (++nChoices >= 256)
                break;
        }
    }

    int nRoll = SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), nTotal);
    for (int i = 0; i < nChoices; ++i)
    {
        if (nRoll < aChoices[i].nWeight)
            return static_cast<unsigned char>(aChoices[i].nUMod);
        nRoll -= aChoices[i].nWeight;
    }
    return 0;
}
