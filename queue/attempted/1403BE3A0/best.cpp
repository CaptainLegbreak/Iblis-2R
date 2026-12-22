#include "D2Assert.h"

struct Seed_1403BE3A0
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

__forceinline unsigned int SEED_RollRandomNumber(Seed_1403BE3A0* pSeed)
{
    unsigned long long n = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(n >> 32);
    pSeed->nLowSeed = (unsigned int)n;
    return (unsigned int)n;
}

__forceinline int SEED_RollLimitedRandomNumber(Seed_1403BE3A0* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    unsigned int nCount = nMax;
    if (nCount & (nCount - 1))
        return SEED_RollRandomNumber(pSeed) % nCount;
    return SEED_RollRandomNumber(pSeed) & (nCount - 1);
}

// A drop table row: chances out of 100000 for the better qualities, and the item to make.
struct Record_1403BE3A0
{
    char pad00[0x6C];
    int nMagic;                             // 0x6C
    int nRare;                              // 0x70
    int nUnique;                            // 0x74
    int n78;                                // 0x78
    int n7C;                                // 0x7C
    char pad80[0x04];
};

struct D2DataTablesStrc
{
    char unk0x0000[0x1518];
    Record_1403BE3A0* pRecords_1518;        // 0x1518
    int nRecords_1520;                      // 0x1520
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

struct D2GameStrc
{
    char pad000[0x104];
    unsigned char nIndex;                   // 0x104
    char pad105;
    unsigned char nVersion;                 // 0x106
};
struct D2UnitStrc;

int sub_00000001403C2AE0(D2GameStrc* pGame, int nA, int nB, int nC, int nD);   // 0x00000001403C2AE0
int sub_000000014032D130(D2UnitStrc* pUnit, int nCode, D2GameStrc* pGame, int nKind, int nQuality, int n5, int n6, int n7);   // 0x000000014032D130

static __forceinline Record_1403BE3A0* GetRecord(unsigned char nVersion, int nIndex)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_0000000141E14C40[nVersion].pDataTables;
    if (nIndex < 0)
        nIndex = 0;
    int nLast = pTables->nRecords_1520 - 1;
    return &pTables->pRecords_1518[nIndex < nLast ? nIndex : nLast];
}

// Makes an item from the game's drop row, rolling its quality (magic by default, then rare, set or unique).
// 0x00000001403BE3A0
int sub_00000001403BE3A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nA, int nB, Seed_1403BE3A0* pSeed)
{
    Record_1403BE3A0* pRecord = GetRecord(pGame->nVersion, pGame->nIndex);
    if (!pRecord)
        return 0;
    int nTotal = pRecord->nMagic + pRecord->nRare + pRecord->nUnique;
    int nCode = sub_00000001403C2AE0(pGame, nA, nB, pRecord->n78, pRecord->n7C);
    int nQuality = 4;
    if (nTotal > 0)
    {
        int nRoll = SEED_RollLimitedRandomNumber(pSeed, 100000);
        if (nRoll < nTotal)
        {
            if (nRoll < pRecord->nUnique)
                nQuality = 7;
            else
                nQuality = (nRoll >= pRecord->nUnique + pRecord->nRare) + 5;
        }
    }
    return sub_000000014032D130(pUnit, nCode, pGame, 4, nQuality, 0, 0, nB);
}
