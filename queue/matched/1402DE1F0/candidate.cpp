#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemFormat;              // 0x106
};
struct D2ItemsTxt
{
    char unk0x000[0xFE];
    unsigned short wVersion;                // 0x0FE
    char unk0x100[0x12E - 0x100];
    short wType;                            // 0x12E
    char unk0x130[0x1C0 - 0x130];
};
struct D2DataTablesStrc
{
    char unk0x0000[0x15A0];
    D2ItemsTxt* pItemsTxt;                  // 0x15A0
    unsigned long long nItemsTxtRecordCount; // 0x15A8
    char unk0x15B0[0x15C8 - 0x15B0];
    D2ItemsTxt* pEnd_15E8;                      // 0x15C8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// non-original: the fifth argument as a small class of one int, as in the sibling 0x1402DDD30; it settles which registers
// the other arguments wait in.
struct IntArg { int n; __forceinline IntArg(int x) : n(x) {} };
int sub_00000001402DDC60(unsigned char nVersion, D2SeedStrc* pSeed, D2ItemsTxt* pItemsTxt, int nArg4, IntArg nArg5, int nArg6);   // 0x00000001402DDC60
// iblis: differs its fifth argument is passed as a small class of one int (same register)

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct ItemChoice
{
    int nItemId;                            // 0x00
    D2ItemsTxt* pItemsTxt;                  // 0x08
};

inline void AddChoice(ItemChoice* pChoices, D2ItemsTxt* pItemsTxt, int nItemId, int* pCount)
{
    if (*pCount >= 0x3FF)
        return;
    ItemChoice* pChoice = &pChoices[*pCount];
    pChoice->pItemsTxt = pItemsTxt;
    pChoice->nItemId = nItemId;
    ++*pCount;
}

inline ItemChoice* GetChoice(ItemChoice* pChoices, int nChoice, int nCount)
{
    if (nChoice > nCount)
        return nullptr;
    return &pChoices[nChoice];
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nNext = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)nNext;
    pSeed->nHighSeed = (unsigned int)(nNext >> 32);
    return pSeed->nLowSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return SEED_RollRandomNumber(pSeed) % (unsigned int)nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// Picks one of the misc items that may drop at the level, all of them as likely; -1 when none may.
// 0x00000001402DE1F0
int sub_00000001402DE1F0(D2GameStrc* pGame, D2SeedStrc* pSeed, int nArg3, int nArg4, int nArg5, int bArg6)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(pGame->nItemFormat);
    ItemChoice aChoices[0x400];
    const unsigned long long nFirst = pDataTables->pEnd_15E8 - pDataTables->pItemsTxt;
    const unsigned long long nRecords = pDataTables->nItemsTxtRecordCount - nFirst;
    int nChoices = 0;
    D2ItemsTxt* pEnd_15E8 = pDataTables->pEnd_15E8;
    if (!pEnd_15E8)
        return -1;
    for (unsigned long long i = 0; i < nRecords; ++i)
    {
        D2ItemsTxt* pItemsTxt = &pEnd_15E8[i];
        if (!bArg6 && pItemsTxt->wType == 0x28)
            continue;
        if (!sub_00000001402DDC60(pGame->nItemFormat, pSeed, pItemsTxt, nArg3, nArg4, nArg5))
            continue;
        if (pGame->nItemFormat == 1 && pItemsTxt->wVersion >= 100)
            continue;
        AddChoice(aChoices, pItemsTxt, (int)(i + nFirst), &nChoices);
    }
    ItemChoice* pChoice = GetChoice(aChoices, SEED_RollLimitedRandomNumber(pSeed, nChoices), nChoices);
    if (!pChoice)
        return -1;
    return pChoice->nItemId;
}
