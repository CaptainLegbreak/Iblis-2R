#include "D2Assert.h"
#include <string.h>

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MonStatsTxt_1402EADA0
{
    char unk0x000[0x3C];
    unsigned char nFlags3C;                 // 0x3C
    unsigned char nFlags3D;                 // 0x3D
    unsigned char nFlags3E;                 // 0x3E
    unsigned char nFlags3F;                 // 0x3F
    char unk0x040[0x64 - 0x40];
    unsigned char nRarity;                  // 0x64
    char unk0x065[0x1FC - 0x65];
};
struct D2DataTablesStrc
{
    char unk0x0000[0xF58];
    D2MonStatsTxt_1402EADA0* pMonStatsTxt;  // 0xF58
    unsigned long long nMonStatsTxtRecordCount;   // 0xF60
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct D2LevelsTxt_1402EADA0
{
    char unk0x00[0x39];
    unsigned char nRangedSpawn;             // 0x39
    unsigned char nMonsterCount;            // 0x3A
    unsigned char nNormalMonsters;          // 0x3B
    unsigned char nNightmareMonsters;       // 0x3C
    char unk0x3D;
    short aNormalMonsters[25];              // 0x3E
    short aNightmareMonsters[25];           // 0x70
};
struct D2MonRegDataStrc
{
    short nMonHcIdx;                        // 0x00
    unsigned char nRarity;                  // 0x02
    char unk0x03[0x34 - 0x03];
};
struct D2MonRegionStrc
{
    char unk0x00[0x10];
    unsigned char nMonCount;                // 0x10
    unsigned char nTotalRarity;             // 0x11
    unsigned char nSpawnCount;              // 0x12
    char unk0x13;
    D2MonRegDataStrc aMonData[13];          // 0x14
};

__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    D2SeedStrc t; *(unsigned long long*)&t = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed; *pSeed = t; const unsigned int lSeed = t.nLowSeed;
    return (unsigned int)lSeed;
}
__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (((unsigned int)nMax - 1) & (unsigned int)nMax)
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
__forceinline D2MonStatsTxt_1402EADA0* DATATBLS_GetMonStatsTxtRecord(unsigned char nVersion, int nMonsterId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    if (nMonsterId >= 0 && (unsigned long long)nMonsterId < pTables->nMonStatsTxtRecordCount)
        return &pTables->pMonStatsTxt[nMonsterId];
    return nullptr;
}

__forceinline int Min(int a, int b) { return a <= b ? a : b; }
template <class T>
__forceinline void CopyItems_1402EADA0(T* pDest, const T* pSource, unsigned long long nCount)
{
    if (nCount)
        memcpy(pDest, pSource, nCount * sizeof(T));
}

// Picks the monsters that can appear in a level, at random and each at most once, from the level's list for the difficulty.
// 0x00000001402EADA0
void sub_00000001402EADA0(unsigned char nVersion, D2LevelsTxt_1402EADA0* pLevelsTxt, D2MonRegionStrc* pRegion, D2SeedStrc* pSeed, int bNightmare)
{
    short aMonsters[25];
    D2MonRegDataStrc* pData = pRegion->aMonData;
    int nMonsters = pLevelsTxt->nMonsterCount;
    if (nMonsters > 13)
        nMonsters = 13;
    int nLeft; const unsigned char N = pLevelsTxt->nNormalMonsters;
    if (bNightmare)
    {
        nLeft = pLevelsTxt->nNightmareMonsters; if (nMonsters > nLeft) nMonsters = nLeft; CopyItems_1402EADA0(aMonsters, pLevelsTxt->aNightmareMonsters, pLevelsTxt->nNightmareMonsters);
    }
    else
    {
        nLeft = N; if (nMonsters > nLeft) nMonsters = nLeft; CopyItems_1402EADA0(aMonsters, pLevelsTxt->aNormalMonsters, N);
    }
    for (int i = 0; i < nMonsters; ++i)
    {
        if (nLeft <= 0)
            break;
        int nPick = SEED_RollLimitedRandomNumber(pSeed, nLeft);
        short nMonsterId = aMonsters[nPick];
        if (i == 0 && pLevelsTxt->nRangedSpawn)
        {
            for (int j = 0; j < 20; ++j)
            {
                D2MonStatsTxt_1402EADA0* pMonStats = DATATBLS_GetMonStatsTxtRecord(nVersion, nMonsterId);
                if (pMonStats && (pMonStats->nFlags3F & 0x10))
                    break;
                nPick = SEED_RollLimitedRandomNumber(pSeed, nLeft);
                nMonsterId = aMonsters[nPick];
            }
        }
        --nLeft;
        if (nPick < nLeft)
            memcpy(aMonsters + nPick, aMonsters + nPick + 1, (nLeft - nPick) * sizeof(short));
        D2MonStatsTxt_1402EADA0* pMonStats = DATATBLS_GetMonStatsTxtRecord(nVersion, nMonsterId);
        if (pMonStats && (pMonStats->nFlags3C & 1))
        {
            pData->nMonHcIdx = nMonsterId;
            pData->nRarity = pMonStats->nRarity;
            pRegion->nTotalRarity += pMonStats->nRarity;
            ++pRegion->nSpawnCount;
            ++pRegion->nMonCount;
            ++pData;
        }
    }
}
