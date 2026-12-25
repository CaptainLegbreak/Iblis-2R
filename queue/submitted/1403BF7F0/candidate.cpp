// Picks a random item that can drop at the level: starts at a random item record, collects up to 256 that fit and
// rolls one of them.
#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x21];
    unsigned short nItemFormat;             // 0x128
    char unk0x12A[0x7E];
    D2SeedStrc pGameSeed;                   // 0x1A8
};

struct D2ItemsTxt
{
    char unk0x000[0xFE];
    unsigned short wVersion;                // 0x0FE
    char unk0x100[0xD];
    unsigned char nLevel;                   // 0x10D
    char unk0x10E[0x35];
    unsigned char nSpawnable;               // 0x143
    char unk0x144[0x7C];
};

struct D2ItemsTxtTable
{
    D2ItemsTxt* pItemsTxt;                  // 0x00
    unsigned long long nItemsTxtRecordCount;// 0x08
};

struct D2DataTablesStrc
{
    char unk0x0000[0x15A0];
    D2ItemsTxtTable tItems;                 // 0x15A0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* unk0x08;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
int sub_000000014022CB10(unsigned char nVersion, int nItemId, int nMode);   // 0x000000014022CB10

inline D2ItemsTxtTable* DATATBLS_GetItemsTable(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return &g_aDataTables[nVersion].pDataTables->tItems;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    return static_cast<unsigned int>(nSeed);
}

__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline unsigned long long DATATBLS_GetNextItemId(unsigned long long nItemId, unsigned long long nCount)
{
    ++nItemId;
    if (nItemId >= nCount)
        nItemId = 0;
    return nItemId;
}

// 0x00000001403BF7F0
unsigned short sub_00000001403BF7F0(D2GameStrc* pGame, int nLevel, int nMode)
{
    D2ItemsTxtTable* pItems = DATATBLS_GetItemsTable(pGame->nItemsTxtVersion);
    D2_ASSERT(pItems);

    const unsigned int nStart = SEED_RollLimitedRandomNumber(&pGame->pGameSeed, static_cast<int>(pItems->nItemsTxtRecordCount));
    const unsigned long long nEnd = nStart == 0 ? pItems->nItemsTxtRecordCount - 1 : nStart - 1;
    unsigned short aItems[256];
    int nItems = 0;
    for (unsigned long long i = nStart; i != nEnd && nItems < 256; i = DATATBLS_GetNextItemId(i, pItems->nItemsTxtRecordCount))
    {
        if (sub_000000014022CB10(pGame->nItemsTxtVersion, static_cast<int>(i), nMode))
        {
            D2ItemsTxt* pItem = &pItems->pItemsTxt[i];
            if (pItem->nSpawnable && (pItem->wVersion < 100 || pGame->nItemFormat >= 100) && pItem->nLevel <= nLevel)
            {
                aItems[nItems++] = static_cast<unsigned short>(i);
            }
        }
    }

    if (!nItems)
        return 0;
    return aItems[SEED_RollLimitedRandomNumber(&pGame->pGameSeed, nItems)];
}
