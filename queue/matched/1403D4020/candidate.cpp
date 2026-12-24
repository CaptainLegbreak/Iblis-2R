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
struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned short wTypeFlags;              // 0x1A
    char unk0x1C[0x20 - 0x1C];
    unsigned char nMonUMods[9];             // 0x20
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x10 - 0x08];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x018[0x28 - 0x18];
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
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Map_1403D3A30
{
    unsigned long long nBuckets;            // 0x00
    Node_1403D3A30** pBuckets;              // 0x08

    ~Map_1403D3A30()
    {
        Member_140079D20(reinterpret_cast<D2BucketTable*>(this));
    }
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

unsigned char sub_00000001403D3A30(D2GameStrc* pGame, D2UnitStrc* pUnit, const Map_1403D3A30* pBonus);   // 0x00000001403D3A30
unsigned char sub_00000001403D3CF0(D2GameStrc* pGame, D2UnitStrc* pUnit, const bool* pUsed, const Map_1403D3A30* pBonus, bool* pbForced);   // 0x00000001403D3CF0
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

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

__forceinline D2MonUModTxt* GetMonUModTxtRecord(D2DataTablesStrc* pTables, int nIndex)
{
    if (nIndex >= static_cast<int>(pTables->nMonUModTxtRecordCount))
        return nullptr;
    const unsigned long long nEntry = static_cast<unsigned int>(nIndex);
    return nEntry < pTables->nMonUModTxtRecordCount ? &pTables->pMonUModTxt[nEntry] : nullptr;
}

__forceinline int GetMonUModConstant(unsigned char nVersion, int nIndex)
{
    D2MonUModTxt* pRecord = GetMonUModTxtRecord(GetTables(nVersion), nIndex);
    return pRecord ? pRecord->nConstant : 0;
}

__forceinline unsigned char* MONSTERS_GetUMods(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->nMonUMods;
    return nullptr;
}

__forceinline unsigned char* MONSTERS_GetDataUMods(D2MonsterDataStrc* pData)
{
    if (!pData)
        return nullptr;
    return pData->nMonUMods;
}

__forceinline void MONSTERS_SetTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->wTypeFlags |= nFlag;
}

__forceinline void MONSTERS_AddUMod(D2UnitStrc* pUnit, unsigned char nUMod)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return;
    D2MonsterDataStrc* pData = pUnit->pMonsterData;
    const unsigned char* pSlot = pData->nMonUMods;
    for (int i = 0; i < 9; ++pSlot, ++i)
    {
        if (!*pSlot)
        {
            pData->nMonUMods[static_cast<unsigned int>(i)] = nUMod;
            return;
        }
    }
}

__forceinline int MONSTERS_CountUMods(const unsigned char* pUMods)
{
    for (int i = 0; i < 9; ++pUMods, ++i)
    {
        if (!*pUMods)
            return i;
    }
    return 9;
}

// Gives a monster its random modifiers: now and then it becomes a champion with one champion modifier, otherwise it gets
// between nMin and nMax modifiers that it doesn't have yet, up to nine in all.
// 0x00000001403D4020
void sub_00000001403D4020(D2GameStrc* pGame, D2UnitStrc* pUnit, int bChampion, int nMin, int nMax, Map_1403D3A30 tBonus)
{
    if (!pGame)
        return;
    if (sub_0000000140377340(pGame, pUnit).nFirst >= 3)
        return;
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    unsigned char* pUMods = MONSTERS_GetDataUMods(pUnit->pMonsterData);
    if (!pUMods)
        return;
    const unsigned int nUsed = MONSTERS_CountUMods(pUMods);
    if (nUsed >= 8)
        return;
    D2SeedStrc* pSeed = &pUnit->pSeed;
    if (!pSeed)
        return;

    if (bChampion)
    {
        const int nRoll = SEED_RollLimitedRandomNumber(pSeed, 100);
        if (nRoll < GetMonUModConstant(pGame->nItemsTxtVersion, 0))
        {
            MONSTERS_SetTypeFlag(pUnit, 4);
            MONSTERS_AddUMod(pUnit, sub_00000001403D3A30(pGame, pUnit, &tBonus));
            return;
        }
    }

    const int nPicked = SEED_RollLimitedRandomNumber(pSeed, nMax - nMin + 1) + nMin;
    int nCount = nPicked + static_cast<int>(nUsed) >= 9 ? 9 - static_cast<int>(nUsed) : nPicked;

    bool bUsed[256];
    memset(bUsed, 0, static_cast<int>(GetTables(pGame->nItemsTxtVersion)->nMonUModTxtRecordCount));
    for (long long i = 0; i < nUsed; ++i)
        bUsed[pUMods[i]] = true;
    unsigned char* pSlot = &pUMods[nUsed];
    for (; nCount; --nCount, ++pSlot)
    {
        bool bForced = false;
        const unsigned char nUMod = sub_00000001403D3CF0(pGame, pUnit, bUsed, &tBonus, &bForced);
        if (!nUMod)
            return;
        *pSlot = nUMod;
        bUsed[nUMod] = true;
    }
}
