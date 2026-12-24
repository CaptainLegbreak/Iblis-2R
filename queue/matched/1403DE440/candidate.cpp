// Spawns a room's monster group: rolls how many (the group's min to max), then picks entries from its table by weight
// and rolls each entry's own count, placing monsters until the total is reached; a per-entry count map keeps each
// entry under its maximum.
#include "D2Assert.h"

struct D2GameStrc;
struct Seed_1403DDFF0 { unsigned int nLow; unsigned int nHigh; };
struct D2RoomSpawn_1403DE440
{
    char p00[0x28];
    Seed_1403DDFF0 tSeed;                   // 0x28
};
struct Entry_1403DDFF0
{
    int nId;
    unsigned char bAlways;
    unsigned char pad5[7];
    int nWeight;
    int nMin;                               // 0x10
    int nMax;                               // 0x14
};
struct Table_1403DDFF0
{
    int nUnk0;                              // 0x00
    int nMin;                               // 0x04
    int nMax;                               // 0x08
    int nUnkC;                              // 0x0C
    Entry_1403DDFF0* pEntries;              // 0x10
    unsigned long long nCount;              // 0x18
};
struct Value_1403DFB20
{
    int nCount;                             // 0x00
    int nState;                             // 0x04
};
struct Map_1403DFB20
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    Value_1403DFB20* Get(const unsigned long long& nKey);   // 0x00000001403DFB20
};
struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220* pMap, unsigned long long nRequested);   // 0x00000001400F9220
void Member_140079D20(Map_1403DFB20* pMap);   // 0x0000000140085E30
// iblis: differs the map's own type; its first two words are the bucket table the destructor frees
Entry_1403DDFF0* sub_00000001403DDFF0(Table_1403DDFF0* pTable, Seed_1403DDFF0* pSeed, Map_1403DFB20* pCounts);   // 0x00000001403DDFF0
short sub_00000001403DE130(D2RoomSpawn_1403DE440* pSpawn, Entry_1403DDFF0* pEntry, int* pState);   // 0x00000001403DE130
bool sub_00000001403DE2B0(D2GameStrc* pGame, D2RoomSpawn_1403DE440* pSpawn, unsigned short nMonsterId);   // 0x00000001403DE2B0

__forceinline unsigned int SEED_RollRandomNumber(Seed_1403DDFF0* pSeed)
{
    unsigned long long nSeed = pSeed->nLow * 1791398085ULL + pSeed->nHigh;
    pSeed->nLow = static_cast<unsigned int>(nSeed);
    pSeed->nHigh = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}
__forceinline int SEED_RollLimitedRandomNumber(Seed_1403DDFF0* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
__forceinline int SEED_RollRangedRandomNumber(Seed_1403DDFF0* pSeed, const int& nMin, int nMax)
{
    return nMin + SEED_RollLimitedRandomNumber(pSeed, nMax - nMin + 1);
}

// 0x00000001403DE440
void sub_00000001403DE440(D2GameStrc* pGame, D2RoomSpawn_1403DE440* pSpawn, Table_1403DDFF0* pTable)
{
    D2_ASSERT(pSpawn);

    const int nTotal = SEED_RollRangedRandomNumber(&pSpawn->tSeed, pTable->nMin, pTable->nMax);
    if (nTotal <= 0)
        return;

    Map_1403DFB20 tCounts;
    tCounts.nBuckets = 8;
    tCounts.nSize = 0;
    tCounts.ppBuckets = nullptr;
    tCounts.fMaxLoad = 1.0f;
    sub_00000001400F9220((U64HashTable_1400F9220*)&tCounts, (unsigned long long)((float)pTable->nCount / tCounts.fMaxLoad + 0.5f));

    for (int i = 0; i < nTotal; ++i)
    {
        Entry_1403DDFF0* pEntry = sub_00000001403DDFF0(pTable, &pSpawn->tSeed, &tCounts);
        if (!pEntry)
            continue;
        const int nCount = SEED_RollRangedRandomNumber(&pSpawn->tSeed, pEntry->nMin, pEntry->nMax);
        if (nCount <= 0)
            continue;
        const int nPlace = i + nCount > nTotal ? nTotal - i : nCount;
        for (int j = 0; j < nPlace; ++j)
        {
            const short nMonsterId = sub_00000001403DE130(pSpawn, pEntry, &tCounts.Get(reinterpret_cast<unsigned long long&>(pEntry))->nState);
            if (nMonsterId > -1 && sub_00000001403DE2B0(pGame, pSpawn, nMonsterId))
                ++tCounts.Get(reinterpret_cast<unsigned long long&>(pEntry))->nCount;
        }
        i += nPlace - 1;
    }

    Member_140079D20(&tCounts);
}
