#include "D2Assert.h"

struct StatList;
struct StatRecord;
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
inline unsigned long long SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
}
inline unsigned int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return static_cast<unsigned int>(SEED_Roll(pSeed)) % nMax;
    return static_cast<unsigned int>(SEED_Roll(pSeed)) & (nMax - 1);
}
struct D2NpcItemCacheStrc
{
    unsigned char nMin;                     // 0x00
    unsigned char nMax;                     // 0x01
    unsigned char nMagicMin;                // 0x02
    unsigned char nMagicMax;                // 0x03
    unsigned int dwCode;                    // 0x04
    unsigned char nMagicLevel;              // 0x08
    char unk0x09[0x3];
};
struct D2NpcRecordStrc
{
    short nNPC;                             // 0x00
    char unk0x02[0x36];
    unsigned long long nTicks;              // 0x38
    D2NpcItemCacheStrc* pItemCache;         // 0x40
    unsigned long long nItems;              // 0x48
    char unk0x50[0x8];
    unsigned int* pPermCache;               // 0x58
    unsigned long long nPerms;              // 0x60
    char unk0x68[0x10];
};
struct NpcSpan
{
    D2NpcRecordStrc* p;                     // 0x00
    unsigned long long n;                   // 0x08
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x0106
    char unk0x0107[0x21];
    unsigned short wItemFormat;             // 0x0128
    char unk0x012A[0x370E];
    NpcSpan tNpcs;                          // 0x3838
    char unk0x3848[0x1E08];
    D2SeedStrc tNpcSeed;                    // 0x5650
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char unk0x10[0x78];
    StatList* stats;                        // 0x088
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_14025BCE0
{
    char unk0x00[0x80];
    unsigned int dwCode;                    // 0x80
    char unk0x84[0x60];
    unsigned char nBits;                    // 0xE4
    char unk0xE5[0x19];
    unsigned short wVersion;                // 0xFE
    char unk0x100[0xD];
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
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
struct Unit;
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey);   // 0x00000001407D2F30
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int sub_00000001402726B0(Unit* pItem);   // 0x00000001402726B0
int SUNITNPC_CapStoreItemLevel(D2GameStrc* pGame, D2UnitStrc* pNpc, int nItemLevel);   // 0x00000001403BC910
D2UnitStrc* D2GAME_NPC_GenerateStoreItem(D2UnitStrc* pNpc, unsigned int dwCode, D2GameStrc* pGame, int bUnused, int nQuality, int nItemLevel, int nLevel);   // 0x00000001403BBD40

inline int STATLIST_UnitGetStatValue(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(stats, (nStat << 16) + nLayer, pRecord);
}
inline int UNITS_GetClassId(const D2UnitStrc* pUnit)
{
    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    return nClassId;
}
inline D2NpcRecordStrc* SUNITPROXY_GetNpcRecordFromClassId(D2GameStrc* pGame, short nNpc)
{
    D2NpcRecordStrc* pList = pGame->tNpcs.p;
    for (int i = 0; i < pGame->tNpcs.n; ++i)
    {
        if (pList[i].nNPC == nNpc)
            return &pList[i];
    }
    D2_ASSERT(nNpc);
    return nullptr;
}
inline Record_14025BCE0* DATATBLS_GetItemRecordFromItemCode(unsigned char nVersion, unsigned int dwCode)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    const int nItemId = sub_00000001407D2F30(pDataTables->pItemCodes, dwCode);
    if (nItemId < 0)
        return nullptr;
    return &pDataTables->pRecords[nItemId];
}
inline int DATATBLS_GetItemIdFromCode(unsigned char nVersion, unsigned int nCode)
{
    const int nItemId = sub_00000001407D2F30(DATATBLS_GetDataTables(nVersion)->pItemCodes, nCode);
    return nItemId < 0 ? 0 : nItemId;
}
inline int ITEMS_CheckBitField1Flag1(unsigned char nVersion, int nItemId)
{
    const Record_14025BCE0* pItemsTxt = sub_000000014025BCE0(nVersion, nItemId);
    D2_ASSERT(pItemsTxt);
    return pItemsTxt->nBits & 1;
}
inline unsigned int SEED_RollRange(D2SeedStrc* pSeed, unsigned int nRange)
{
    if (nRange & (nRange - 1))
        return static_cast<unsigned int>(SEED_Roll(pSeed)) % nRange;
    return static_cast<unsigned int>(SEED_Roll(pSeed)) & (nRange - 1);
}
inline unsigned int SEED_RollRange2(D2SeedStrc* pSeed, unsigned int nRange)
{
    const unsigned int nRoll = static_cast<unsigned int>(SEED_Roll(pSeed));
    if (!(nRange & (nRange - 1)))
        return nRoll & (nRange - 1);
    return nRoll % nRange;
}
inline unsigned int SEED_RollBetween(D2SeedStrc* pSeed, unsigned int nMin, unsigned int nMax)
{
    if (nMax <= nMin)
        return nMin;
    const unsigned int nRange = nMax - nMin;
    if (nRange & (nRange - 1))
        return nMin + static_cast<unsigned int>(SEED_Roll(pSeed)) % nRange;
    return nMin + (static_cast<unsigned int>(SEED_Roll(pSeed)) & (nRange - 1));
}
inline unsigned int SEED_RollBetweenInt(D2SeedStrc* pSeed, int nMin, int nMax)
{
    if (nMax <= nMin)
        return nMin;
    const int nRange = nMax - nMin;
    if (nRange & (nRange - 1))
        return nMin + static_cast<unsigned int>(SEED_Roll(pSeed)) % nRange;
    return nMin + (static_cast<unsigned int>(SEED_Roll(pSeed)) & (nRange - 1));
}
inline int D2_MAX(int a, int b) { return a > b ? a : b; }
inline int SUNITNPC_RollStoreItemQuality(D2SeedStrc* pSeed, int nItemLevel)
{
    const unsigned int nRand = static_cast<unsigned int>(SEED_Roll(pSeed)) % 100;
    if (nItemLevel < 5)
        return nRand <= 90 ? 2 : 1;
    if (nItemLevel < 10)
        return nRand > 85 ? 3 : 2;
    if (nRand < 75)
        return 2;
    return 3;
}

// Fills the shop of a townsperson for the player's level.
// 0x00000001403BC9E0
void D2GAME_NPC_FillStoreInventory(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc)
{
    D2NpcRecordStrc* pNpcRecord = SUNITPROXY_GetNpcRecordFromClassId(pGame, static_cast<short>(UNITS_GetClassId(pNpc)));
    pNpcRecord->nTicks = GetTickCount64();
    int nFailed = 0;
    const int nLevel = STATLIST_UnitGetStatValue(pPlayer, 12, 0);
    const int nItemLevel = SUNITNPC_CapStoreItemLevel(pGame, pNpc, nLevel + 5);
    for (int i = 0; i < pNpcRecord->nItems; ++i)
    {
        const Record_14025BCE0* pItemsTxt = DATATBLS_GetItemRecordFromItemCode(pGame->nItemsTxtVersion, pNpcRecord->pItemCache[i].dwCode);
        if (pItemsTxt->nLevel > nItemLevel)
            continue;
        unsigned int nNormalItems;
        if (nItemLevel >= 25)
            nNormalItems = 0;
        else
            nNormalItems = SEED_RollBetweenInt(&pGame->tNpcSeed, pNpcRecord->pItemCache[i].nMin, pNpcRecord->pItemCache[i].nMax + 1);
        if (pItemsTxt->wVersion >= 100 && pGame->wItemFormat < 100)
            continue;
        for (unsigned int j = 0; j < nNormalItems; ++j)
        {
            const int nQuality = SUNITNPC_RollStoreItemQuality(&pGame->tNpcSeed, nItemLevel);
            if (!D2GAME_NPC_GenerateStoreItem(pNpc, pNpcRecord->pItemCache[i].dwCode, pGame, nLevel, nQuality, nItemLevel, nLevel))
                ++nFailed;
            if (nFailed > 32)
                return;
        }
        const int nItemId = DATATBLS_GetItemIdFromCode(pGame->nItemsTxtVersion, pNpcRecord->pItemCache[i].dwCode);
        if (ITEMS_CheckBitField1Flag1(pGame->nItemsTxtVersion, nItemId) == 1 && pNpcRecord->pItemCache[i].nMagicLevel <= nItemLevel)
        {
            int nMinItems = 1;
            if (nItemLevel >= 25)
                nMinItems = SEED_RollBetween(&pGame->tNpcSeed, 1, 3) + 1;
            const unsigned int nMagicItems = SEED_RollBetween(&pGame->tNpcSeed, pNpcRecord->pItemCache[i].nMagicMin, pNpcRecord->pItemCache[i].nMagicMax + nMinItems);
            for (unsigned int j = 0; j < nMagicItems; ++j)
            {
                if (!D2GAME_NPC_GenerateStoreItem(pNpc, pNpcRecord->pItemCache[i].dwCode, pGame, nLevel, 4, nItemLevel, nLevel))
                    ++nFailed;
            }
        }
    }
    for (int i = 0; i < pNpcRecord->nPerms; ++i)
    {
        D2UnitStrc* pItem = D2GAME_NPC_GenerateStoreItem(pNpc, pNpcRecord->pPermCache[i], pGame, nLevel, 2, nItemLevel, nLevel);
        if (pItem)
        {
            const unsigned int dwCode = DATATBLS_GetItemRecordFromItemCode(pGame->nItemsTxtVersion, pNpcRecord->pPermCache[i])->dwCode;
            if (dwCode == 0x20767161 || dwCode == 0x20767163)
                sub_0000000140254410(reinterpret_cast<Unit*>(pItem), 70, sub_00000001402726B0(reinterpret_cast<Unit*>(pItem)), 0);
        }
        else
        {
            ++nFailed;
        }
        if (nFailed > 32)
            break;
    }
}
