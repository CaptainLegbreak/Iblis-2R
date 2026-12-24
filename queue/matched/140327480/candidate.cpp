#include "D2Assert.h"

// Picks at random, from the game's seed, one record of a table range that fits (and in the classic version only
// records whose level is below 100); returns its index, or -1 when none fits. A sibling of 0x00000001403CB820 and 0x0000000140327220 (this one walks the range that ends where that one starts).

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nVersion;                 // 0x106
};

struct Record_140327480
{
    char _unk0x000[0xFE];
    unsigned short nLevel;                  // 0xFE
    char _unk0x100[0x1C0 - 0x100];
};

struct D2DataTablesStrc
{
    char _unk0x0000[0x15C0];
    Record_140327480* pRecords;             // 0x15C0
    char _unk0x15C8[0x15D8 - 0x15C8];
    Record_140327480* pBegin_15D8;          // 0x15D8
    Record_140327480* pFirst;               // 0x15E0
    Record_140327480* pEnd_15E8;            // 0x15E8
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// non-original: the fifth argument as a small class of one int; with the copy through a reference in the caller it
// steers which registers and home slot the compiler hands out (found by the permuter, contrib/permute/walk.py).
struct IntArg_140327480
{
    int n;
    __forceinline IntArg_140327480(int x) : n(x) {}
};
int sub_0000000140327150(unsigned char nVersion, D2SeedStrc* pSeed, Record_140327480* pRecord, int a4, IntArg_140327480 a5, int a6);   // 0x0000000140327150
// iblis: differs its fifth argument is passed as a small class of one int (same register)

struct Candidate_140327480
{
    int nIndex;                             // 0x00
    Record_140327480* pRecord;              // 0x08
};

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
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

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// 0x0000000140327480
int sub_0000000140327480(D2GameStrc* pGame, D2SeedStrc* pSeed, int a3, int a4, int a5)
{
    int nA4 = a4;   // non-original: see IntArg_140327480
    int& rA4 = nA4;
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(pGame->nVersion);
    int nCandidates = 0;
    int nPick = 0;
    Record_140327480* pRecord = pDataTables->pBegin_15D8;
    const long long nBase = pRecord - pDataTables->pRecords;
    const unsigned long long nCount = pDataTables->pFirst - pRecord;
    if (!pRecord)
    {
        return -1;
    }

    Candidate_140327480 aCandidates[1024];
    unsigned long long i = 0;
    if (nCount)
    {
        long long nStored = 0;
        Candidate_140327480* pOut = aCandidates;
        do
        {
            if (sub_0000000140327150(pGame->nVersion, pSeed, pRecord, a3, rA4, a5) && (pGame->nVersion != 1 || pRecord->nLevel < 100) && nStored < 1023)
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

    nPick = SEED_RollLimitedRandomNumber(pSeed, nCandidates);
    if (nPick > nCandidates)
    {
        return -1;
    }

    Candidate_140327480* pCandidate = &aCandidates[nPick];
    if (!pCandidate)
    {
        return -1;
    }
    return pCandidate->nIndex;
}
