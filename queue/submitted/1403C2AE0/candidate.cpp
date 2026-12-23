// SUNITNPC_RollGambleUpgrade: a gambled item may come out as its exceptional, then its elite version, by item level.
// After Iblis-Codex's SUNITNPC_RollGambleUpgrade (Source/D2Game/UNIT/SUNITNPC.CPP).
#include "D2Assert.h"

struct Table_1407D2F30;
union D2SeedStrc
{
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
    unsigned long long lSeed;
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x0107[0x5549];
    D2SeedStrc tNpcSeed;                    // 0x5650
};
struct Record_14025BCE0
{
    char unk0x000[0x88];
    unsigned int dwUberCode;                // 0x088
    unsigned int elite;                     // 0x08C
    char unk0x090[0x7D];
    unsigned char nLevel;                   // 0x10D
    char unk0x10E[0xB2];
};
struct D2DataTablesStrc
{
    char unk0x0000[0x258];
    const Table_1407D2F30* pItemCodes;      // 0x0258
    char unk0x0260[0x1360];
    Record_14025BCE0* pRecords;             // 0x15C0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey);   // 0x00000001407D2F30

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline Record_14025BCE0* DATATBLS_GetItemRecordFromItemCode(unsigned char nVersion, unsigned int dwCode, int* pItemId)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    const int nItemId = sub_00000001407D2F30(pTables->pItemCodes, dwCode);
    if (nItemId >= 0)
    {
        *pItemId = nItemId;
        return &pTables->pRecords[nItemId];
    }
    return nullptr;
}

inline unsigned long long SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
}

// 0x00000001403C2AE0
int SUNITNPC_RollGambleUpgrade(D2GameStrc* pGame, int nItemId, int nItemLevel, int nUberChance, int nUltraChance)
{
    if (pGame->nItemsTxtVersion == 1)
        return nItemId;

    Record_14025BCE0* pItemsTxtRecord = sub_000000014025BCE0(pGame->nItemsTxtVersion, nItemId);
    if (!pItemsTxtRecord)
        return nItemId;

    D2SeedStrc* pSeed = &pGame->tNpcSeed;
    const unsigned int dwUltraCode = pItemsTxtRecord->elite;
    int nNewItemId;
    if (pItemsTxtRecord->dwUberCode != 0x20202020 && pItemsTxtRecord->dwUberCode)
    {
        Record_14025BCE0* pUberItemsTxtRecord = DATATBLS_GetItemRecordFromItemCode(pGame->nItemsTxtVersion, pItemsTxtRecord->dwUberCode, &nNewItemId);
        if (pUberItemsTxtRecord)
        {
            const int nUberItemChance = (nItemLevel - pUberItemsTxtRecord->nLevel) * nUberChance + 1;
            if (nUberItemChance > 0)
            {
                if ((int)((unsigned int)SEED_Roll(pSeed) % 10000) < nUberItemChance)
                    return nNewItemId;

                if (pItemsTxtRecord->elite != 0x20202020 && pItemsTxtRecord->elite)
                {
                    Record_14025BCE0* pUltraItemsTxtRecord = DATATBLS_GetItemRecordFromItemCode(pGame->nItemsTxtVersion, dwUltraCode, &nNewItemId);
                    if (pUltraItemsTxtRecord)
                    {
                        const int nUltraItemChance = (nItemLevel - pUltraItemsTxtRecord->nLevel) * nUltraChance + 1;
                        if (nUltraItemChance > 0 && (int)((unsigned int)SEED_Roll(pSeed) % 10000) < nUltraItemChance)
                            return nNewItemId;
                    }
                }
            }
        }
    }

    return nItemId;
}
