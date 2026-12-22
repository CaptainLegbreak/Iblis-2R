#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2SeedStrc
{
    unsigned int nLowSeed;                      // 0x00
    unsigned int nHighSeed;                     // 0x04
};

__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long n = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(n >> 32);
    pSeed->nLowSeed = (unsigned int)n;
    return (unsigned int)n;
}

__forceinline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    unsigned int nCount = nMax;
    if (nCount & (nCount - 1))
        return SEED_RollRandomNumber(pSeed) % nCount;
    return SEED_RollRandomNumber(pSeed) & (nCount - 1);
}

struct Record_14006CAE0
{
    char ab00[0x3E];                        // 0x00
    unsigned short wFlags;                  // 0x3E
    char ab40[0x14];                        // 0x40
    short n54;                              // 0x54
    char ab56[0x1A6];                       // 0x56
};

struct D2DataTablesStrc
{
    char unk0x00[0xF90];
    Record_14006CAE0* pRecords_1368;        // 0xF90
    unsigned long long nRecords_1368;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

Record_14006CAE0* sub_000000014006CAE0(uint8_t nVersion, int nId);   // 0x000000014006CAE0

// 0x14006CAE0's body, inlined twice by LTCG.
__forceinline Record_14006CAE0* GetMonsterRecord(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_1368)
            return &pDataTables->pRecords_1368[nId];
    }
    return nullptr;
}

struct Record14029FB60
{
    char ab00[0x45];                        // 0x00
    uint8_t nMonsters;                      // 0x45
    char ab46[0x64];                        // 0x46
    short anMonsters[0x75];                 // 0xAA
};
Record14029FB60* sub_000000014029FB60(unsigned char nSlot, int nId);   // 0x000000014029FB60

struct Game_1403E05F0
{
    char ab000[0x104];                      // 0x000
    bool b104;                              // 0x104
    char ab105;                             // 0x105
    uint8_t nDataVersion;                   // 0x106
};

struct RegionMonster_1403E05F0
{
    short nMonster;                         // 0x00
    uint8_t nRarity;                        // 0x02
    char ab03[0x31];                        // 0x03
};

struct Region_1403E05F0
{
    char ab000[0x1C];                       // 0x000
    uint8_t nMonsters;                      // 0x01C
    uint8_t nTotalRarity;                   // 0x01D
    char ab01E[2];                          // 0x01E
    RegionMonster_1403E05F0 aMonsters[13];  // 0x020
    char ab2C4[8];                          // 0x2C4
    int nLevel;                             // 0x2CC
};

struct D2RoomStrc
{
    char ab000[0xA0];                       // 0x000
    D2SeedStrc tSeed;                       // 0x0A0
};

inline D2SeedStrc* ROOMS_GetSeed(D2RoomStrc* pRoom)
{
    return pRoom ? &pRoom->tSeed : nullptr;
}

// Picks a monster for a region: from the level's own list when asked, else by the region's rarities, sometimes the
// record's minion type instead. Returns its id and gives its record.
// 0x00000001403E05F0
int sub_00000001403E05F0_PickMonster(Game_1403E05F0* pGame, Region_1403E05F0* pRegion, D2RoomStrc* pRoom, Record_14006CAE0** ppRecord, uint8_t nChance, int bFromLevel)
{
    D2SeedStrc* pSeed = ROOMS_GetSeed(pRoom);
    if (bFromLevel && !pGame->b104)
    {
        Record14029FB60* pLevel = sub_000000014029FB60(pGame->nDataVersion, pRegion->nLevel);
        if (!pLevel->nMonsters)
        {
            *ppRecord = nullptr;
            return 0;
        }
        int nMonster = pLevel->anMonsters[SEED_RollLimitedRandomNumber(pSeed, pLevel->nMonsters)];
        *ppRecord = sub_000000014006CAE0(pGame->nDataVersion, nMonster);
        return nMonster;
    }

    if (!pRegion->nMonsters)
    {
        *ppRecord = nullptr;
        return 0;
    }

    int nRoll = SEED_RollLimitedRandomNumber(pSeed, pRegion->nTotalRarity) + 1;
    RegionMonster_1403E05F0* pEntry = pRegion->aMonsters;
    for (int i = 0; i < pRegion->nMonsters; ++i)
    {
        nRoll -= pEntry->nRarity;
        if (nRoll <= 0)
            break;
        ++pEntry;
    }

    short nMonster = pEntry->nMonster;
    Record_14006CAE0* pRecord = GetMonsterRecord(pGame->nDataVersion, nMonster);
    if (pRecord && pRecord->n54 >= 0 && (pRecord->wFlags & 0x80) && (int)(SEED_RollRandomNumber(pSeed) % 100) > nChance)
        nMonster = pRecord->n54;
    *ppRecord = GetMonsterRecord(pGame->nDataVersion, nMonster);
    return nMonster;
}
