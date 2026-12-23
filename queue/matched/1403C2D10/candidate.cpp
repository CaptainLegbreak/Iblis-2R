#include "D2Assert.h"

struct D2UnitStrc;
struct Inventory;
struct Obj_140284F60;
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
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x0107[0x5549];
    D2SeedStrc tNpcSeed;                    // 0x5650
};
Obj_140284F60* sub_0000000140284F60();   // 0x0000000140284F60
void sub_0000000140284FD0(Inventory* self);   // 0x0000000140284FD0
struct InventoryPtr_1403C2D10
{
    Obj_140284F60* pObject;

    void Reset(Obj_140284F60* p)
    {
        Obj_140284F60* pOld = pObject;
        pObject = p;
        if (pOld)
            sub_0000000140284FD0(reinterpret_cast<Inventory*>(pOld));
    }
};
struct D2PlayerDataStrc
{
    char unk0x00[0x108];
    InventoryPtr_1403C2D10 tGamble;         // 0x108
};
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char unk0x18[0x70];
    StatList* stats;                        // 0x88
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_14025BCE0
{
    char unk0x00[0xFE];
    unsigned short wVersion;                // 0xFE
    char unk0x100[0xC0];
};
struct D2GambleDataTbl
{
    unsigned int* pGambleSelection;         // 0x00
    char unk0x08[0x10];
    int aGambleChooseLimit[100];            // 0x18
};
struct D2DataTablesStrc
{
    char unk0x0000[0x258];
    const Table_1407D2F30* pItemCodes;      // 0x258
    char unk0x0260[0x1360];
    Record_14025BCE0* pRecords;             // 0x15C0
    unsigned int nRecords;                  // 0x15C8
    char unk0x15CC[0x10C];
    D2GambleDataTbl tGamble;                // 0x16D8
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
extern int gnRingId;   // 0x0000000141F6CA3C
extern int gnAmuletId;   // 0x0000000141F6CA40
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey);   // 0x00000001407D2F30
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
D2UnitStrc* sub_00000001403BE3A0(D2GameStrc* pGame, D2UnitStrc* pNpc, int nItemId, int nItemLevel, D2SeedStrc* pSeed);   // 0x00000001403BE3A0
bool sub_00000001403BE260(D2GameStrc* pGame, D2UnitStrc* pNpc, D2UnitStrc* pItem, Obj_140284F60* pInventory);   // 0x00000001403BE260

inline int DATATBLS_GetItemIdFromCode(unsigned char nVersion, unsigned int nCode)
{
    const int nItemId = sub_00000001407D2F30(DATATBLS_GetDataTables(nVersion)->pItemCodes, nCode);
    return nItemId < 0 ? 0 : nItemId;
}
inline D2GambleDataTbl* DATATBLS_GetGambleDataTables(unsigned char nVersion)
{
    return &DATATBLS_GetDataTables(nVersion)->tGamble;
}
inline Record_14025BCE0* DATATBLS_GetItemsTxtRecord(unsigned char nVersion, unsigned int nItemId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nItemId >= pDataTables->nRecords)
        return nullptr;
    return &pDataTables->pRecords[nItemId];
}
inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}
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
inline int D2_MIN(int a, int b) { return a < b ? a : b; }
inline int D2_MAX(int a, int b) { return a > b ? a : b; }

// Fills a player's own gamble window at an npc with 14 items; the first two are a ring and an amulet.
// 0x00000001403C2D10
void D2GAME_STORES_FillGamble(D2GameStrc* pGame, D2UnitStrc* pNpc, D2UnitStrc* pPlayer)
{
    D2GambleDataTbl* pGamble = DATATBLS_GetGambleDataTables(pGame->nItemsTxtVersion);
    if (!pGamble)
        return;
    if (!gnRingId)
        gnRingId = DATATBLS_GetItemIdFromCode(pGame->nItemsTxtVersion, 0x206E6972);
    if (!gnAmuletId)
        gnAmuletId = DATATBLS_GetItemIdFromCode(pGame->nItemsTxtVersion, 0x20756D61);
    UNITS_GetPlayerData(pPlayer)->tGamble.Reset(sub_0000000140284F60());
    const int nPlayerLevel = STATLIST_UnitGetStatValue(pPlayer, 12, 0);
    D2SeedStrc* pSeed = &pGame->tNpcSeed;
    for (int nItems = 0; nItems < 14;)
    {
        int nItemLevel = static_cast<int>(static_cast<unsigned int>(SEED_Roll(pSeed)) % 10);
        for (int nOnce = 1; nOnce; --nOnce)   // non-original, no code
        {
        }
        nItemLevel = D2_MIN(D2_MAX(nItemLevel - 5 + nPlayerLevel, 5), 99);
        int nItemId = pGamble->pGambleSelection[static_cast<int>(SEED_RollLimited(pSeed, pGamble->aGambleChooseLimit[nItemLevel]))];
        if (pGame->nItemsTxtVersion == 1)
        {
            Record_14025BCE0* pItemsTxt = DATATBLS_GetItemsTxtRecord(pGame->nItemsTxtVersion, nItemId);
            if (!pItemsTxt)
                return;
            if (pItemsTxt->wVersion >= 100)
                continue;
        }
        if (nItems < 2)
        {
            nItemId = gnAmuletId;
            if (nItems == 0)
                nItemId = gnRingId;
        }
        ++nItems;
        D2UnitStrc* pItem = sub_00000001403BE3A0(pGame, pNpc, nItemId, nItemLevel, pSeed);
        if (!sub_00000001403BE260(pGame, pNpc, pItem, UNITS_GetPlayerData(pPlayer)->tGamble.pObject))
            return;
    }
}
