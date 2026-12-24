// Spawns a room's monster group by the table's kind: kind 1 picks one entry and places its own rolled count, kind 2
// is 0x1403E1AD0, and any other kind rolls a total and places one monster per weighted pick.
#include "D2Assert.h"

struct D2GameStrc;
struct Seed_1403E1680 { unsigned int nLow; unsigned int nHigh; };
struct D2RoomSpawn_1403E1AD0
{
    char p00[0x28];
    Seed_1403E1680 tSeed;                   // 0x28
};
struct Entry_1403E1680
{
    int nId;
    unsigned char bAlways;
    unsigned char pad5[7];
    int nWeight;
    int nMin;                               // 0x10
    int nMax;                               // 0x14
};
struct Table_1403E1680
{
    int nUnk0;                              // 0x00
    int nMin;                               // 0x04
    int nMax;                               // 0x08
    int nUnkC;                              // 0x0C
    Entry_1403E1680* pEntries;              // 0x10
    unsigned long long nCount;              // 0x18
};
struct Value_1403E2610
{
    int nCount;                             // 0x00
    int nState;                             // 0x04
};
struct Map_1403E2610
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    Value_1403E2610* Get(const unsigned long long& nKey);   // 0x00000001403E2610
};
struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pMap, unsigned long long nRequested);   // 0x00000001400DD330
void Member_14006EFD0(Map_1403E2610* pMap);   // 0x0000000140077120
// iblis: differs the map's own type; its first two words are the bucket table the destructor frees
Entry_1403E1680* sub_00000001403E1680(Table_1403E1680* pTable, Seed_1403E1680* pSeed, Map_1403E2610* pCounts);   // 0x00000001403E1680
short sub_00000001403E17C0(D2RoomSpawn_1403E1AD0* pSpawn, Entry_1403E1680* pEntry, int* pState);   // 0x00000001403E17C0
bool sub_00000001403E1940(D2GameStrc* pGame, D2RoomSpawn_1403E1AD0* pSpawn, unsigned short nMonsterId);   // 0x00000001403E1940

__forceinline unsigned int SEED_RollRandomNumber(Seed_1403E1680* pSeed)
{
    unsigned long long nSeed = pSeed->nLow * 1791398085ULL + pSeed->nHigh;
    pSeed->nLow = static_cast<unsigned int>(nSeed);
    pSeed->nHigh = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}
__forceinline int SEED_RollLimitedRandomNumber(Seed_1403E1680* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
__forceinline int SEED_RollRangedRandomNumber(Seed_1403E1680* pSeed, const int& nMin, int nMax)
{
    return nMin + SEED_RollLimitedRandomNumber(pSeed, nMax - nMin + 1);
}

void sub_00000001403E1AD0(D2GameStrc* pGame, D2RoomSpawn_1403E1AD0* pSpawn, Table_1403E1680* pTable);   // 0x00000001403E1AD0

__forceinline void SpawnMany_1403E1D50(D2GameStrc* pGame, D2RoomSpawn_1403E1AD0* pSpawn, Table_1403E1680* pTable)
{
    if (pSpawn)
    {
        const int nTotal = SEED_RollRangedRandomNumber(&pSpawn->tSeed, pTable->nMin, pTable->nMax);
        if (nTotal <= 0)
            return;

        Map_1403E2610 tCounts;
        tCounts.nBuckets = 8;
        tCounts.nSize = 0;
        tCounts.ppBuckets = nullptr;
        tCounts.fMaxLoad = 1.0f;
        sub_00000001400DD330((U64HashTable_1400DD330*)&tCounts, (unsigned long long)((float)pTable->nCount / tCounts.fMaxLoad + 0.5f));
        for (int i = 0; i < nTotal; ++i)
        {
            Entry_1403E1680* pEntry = sub_00000001403E1680(pTable, &pSpawn->tSeed, &tCounts);
            if (!pEntry)
                continue;
            const short nMonsterId = sub_00000001403E17C0(pSpawn, pEntry, &tCounts.Get(reinterpret_cast<unsigned long long&>(pEntry))->nState);
            if (nMonsterId > -1 && sub_00000001403E1940(pGame, pSpawn, nMonsterId))
                ++tCounts.Get(reinterpret_cast<unsigned long long&>(pEntry))->nCount;
        }
        Member_14006EFD0(&tCounts);
        return;
    }
    D2_ASSERT(false);
}

__forceinline void SpawnOne_1403E1D50(D2GameStrc* pGame, D2RoomSpawn_1403E1AD0* pSpawn, Table_1403E1680* pTable)
{
    D2_ASSERT(pSpawn);
    Map_1403E2610 tCounts;
    tCounts.nBuckets = 8;
    tCounts.nSize = 0;
    tCounts.ppBuckets = nullptr;
    tCounts.fMaxLoad = 1.0f;
    sub_00000001400DD330((U64HashTable_1400DD330*)&tCounts, (unsigned long long)((float)pTable->nCount / tCounts.fMaxLoad + 0.5f));

    Entry_1403E1680* pEntry = sub_00000001403E1680(pTable, &pSpawn->tSeed, &tCounts);
    if (pEntry)
    {
        const int nCount = SEED_RollRangedRandomNumber(&pSpawn->tSeed, pEntry->nMin, pEntry->nMax);
        for (int j = 0; j < nCount; ++j)
        {
            const short nMonsterId = sub_00000001403E17C0(pSpawn, pEntry, &tCounts.Get(reinterpret_cast<unsigned long long&>(pEntry))->nState);
            if (nMonsterId > -1 && sub_00000001403E1940(pGame, pSpawn, nMonsterId))
                ++tCounts.Get(reinterpret_cast<unsigned long long&>(pEntry))->nCount;
        }
    }
    Member_14006EFD0(&tCounts);
}

// 0x00000001403E1D50
void sub_00000001403E1D50(D2GameStrc* pGame, D2RoomSpawn_1403E1AD0* pSpawn, Table_1403E1680* pTable)
{
    switch (pTable->nUnk0)
    {
    case 0:
    default:
        SpawnMany_1403E1D50(pGame, pSpawn, pTable);
        break;
    case 1:
        SpawnOne_1403E1D50(pGame, pSpawn, pTable);
        break;
    case 2:
        sub_00000001403E1AD0(pGame, pSpawn, pTable);
        break;
    }
}
