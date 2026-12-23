#include "D2Assert.h"

// Picks at random one record of a table range (one of two, by bAlternate) that fits the item, seeded by the item's
// own seed; returns its index plus one, or 0 when none fits.

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2ItemDataStrc
{
    char _unk0x00[0x04];
    D2SeedStrc tSeed;                       // 0x04
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x1BD - 0x18];
    unsigned char nVersion;                 // 0x1BD
};

struct Record_1403CB820
{
    char data[0x48];
};

struct RecordRange_1403CB820
{
    Record_1403CB820* pRecords;             // 0x00
    unsigned long long nCount;              // 0x08
    char _unk0x10[0x08];
    Record_1403CB820* pFirst;               // 0x18
    Record_1403CB820* pSecond;              // 0x20
};

struct D2DataTablesStrc
{
    char _unk0x0000[0x1638];
    RecordRange_1403CB820 tRange;           // 0x1638
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

int sub_00000001402D0DF0(D2UnitStrc* pItem, Record_1403CB820* pRecord);   // 0x00000001402D0DF0

struct Candidate_1403CB820
{
    int nIndex;                             // 0x00
    Record_1403CB820* pRecord;              // 0x08
};

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((static_cast<unsigned int>(nMax) - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline D2SeedStrc* ITEMS_GetItemSeed(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return &pItem->pItemData->tSeed;
    return nullptr;
}

// 0x00000001403CB820
unsigned short sub_00000001403CB820(D2UnitStrc* pItem, int bAlternate)
{
    D2_ASSERT(pItem && pItem->nVersion >= 1 && pItem->nVersion <= 3);
    RecordRange_1403CB820* pRange = &g_aDataTables[pItem->nVersion].pDataTables->tRange;
    Record_1403CB820* pRecord = bAlternate ? pRange->pSecond : pRange->pFirst;
    if (!pRecord)
    {
        return 0;
    }

    const long long nBase = pRecord - pRange->pRecords;
    const unsigned long long nCount = bAlternate ? (pRange->pRecords + pRange->nCount) - pRange->pSecond : pRange->pSecond - pRange->pFirst;

    Candidate_1403CB820 aCandidates[512];
    int nCandidates = 0;
    unsigned long long i = 0;
    if (nCount)
    {
        long long nStored = 0;
        Candidate_1403CB820* pOut = aCandidates;
        do
        {
            if (sub_00000001402D0DF0(pItem, pRecord) && nStored < 511)
            {
                pOut->nIndex = (int)(nBase + i);
                pOut->pRecord = pRecord;
                ++nCandidates;
                ++nStored;
                ++pOut;
            }
            ++i;
            ++pRecord;
        } while (i < nCount);
    }

    if (!nCandidates)
    {
        return 0;
    }

    const int nPick = SEED_RollLimitedRandomNumber(ITEMS_GetItemSeed(pItem), nCandidates);
    if (nPick >= nCandidates)
    {
        return 0;
    }

    Candidate_1403CB820* pCandidate = &aCandidates[nPick];
    if (!pCandidate)
    {
        return 0;
    }
    return (unsigned short)(pCandidate->nIndex + 1);
}
