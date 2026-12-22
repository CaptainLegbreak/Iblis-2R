#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1402B5C90
{
    short nKey;                             // 0x00
    char pad2[0x10 - 0x2];
    int nLevel;                             // 0x10
    int nId;                                // 0x14
    char pad18[0x14C - 0x18];
    unsigned short nMin;                    // 0x14C
    unsigned short nMax;                    // 0x14E
};
Record_1402B5C90* sub_00000001402B5C90(uint8_t nVersion, int bHigh, int nId, int nLevel);   // 0x00000001402B5C90

struct Entry_1403C3E40
{
    short nId;                              // 0x00
    int nSeed;                              // 0x04
    int n08;                                // 0x08
    int bPicked;                            // 0x0C
};

struct Vector_1403C3E40
{
    Entry_1403C3E40* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Resize();   // 0x00000001403C3E40
};

struct Seed_1403BB960
{
    unsigned int nLow;
    unsigned int nHigh;
};

struct D2GameStrc
{
    char pad0[0x104];
    unsigned char n104;                     // 0x104
    char pad105;
    unsigned char n106;                     // 0x106
    char pad107[0x5650 - 0x107];
    Seed_1403BB960 tSeed;                   // 0x5650
};

struct Holder_1403BB960
{
    char pad0[0x18];
    Vector_1403C3E40 tEntries;              // 0x18
};

inline unsigned int SEED_Roll(Seed_1403BB960* pSeed)
{
    unsigned long long n = 0x6AC690C5ull * pSeed->nLow + pSeed->nHigh;
    *(unsigned long long*)pSeed = n;
    return (unsigned int)n;
}

inline unsigned int SEED_RollLimited(Seed_1403BB960* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    unsigned int nRoll = SEED_Roll(pSeed);
    if (nMax & (nMax - 1))
        nRoll %= nMax;
    else
        nRoll &= nMax - 1;
    return nRoll;
}

// Fills the holder's list with one entry per id in the level record's range, then picks ten of them at random.
// 0x00000001403BB960
void sub_00000001403BB960(D2GameStrc* pGame, short nLevelId, Holder_1403BB960* pHolder)
{
    if (pHolder->tEntries.nSize)
        return;
    Record_1402B5C90* pRecord = sub_00000001402B5C90(pGame->n106, pGame->n106 != 1, nLevelId, pGame->n104);
    D2_ASSERT(pRecord);
    int nMin = pRecord->nMin;
    int nMax = pRecord->nMax;
    int nCount = nMax - nMin + 1;
    D2_ASSERT(nCount != -1);
    pHolder->tEntries.Resize();
    Entry_1403C3E40* pEntries = pHolder->tEntries.pData;
    if (nMin <= nMax)
    {
        int i = 0;
        do
        {
            if (i >= nCount)
                break;
            pEntries[i].nId = (short)(i + nMin);
            pEntries[i].nSeed = SEED_Roll(&pGame->tSeed);
            pEntries[i].n08 = 0;
            pEntries[i].bPicked = 0;
            ++i;
        } while (i + nMin <= nMax);
    }
    for (int k = 0; k < 10; ++k)
    {
        int i = SEED_RollLimited(&pGame->tSeed, nCount);
        long long nEntries = nCount;
        long long nIndex = i;
        long long nStart = nIndex;
        while (pEntries[nIndex].bPicked || pEntries[nIndex].n08)
        {
            long long nNext = nIndex + 1;
            int nNextId = i + 1;
            nIndex = nNext < nEntries ? nNext : 0;
            if (nIndex == nStart)
                return;
            i = nNext < nEntries ? nNextId : 0;
        }
        pEntries[i].bPicked = 1;
    }
}
