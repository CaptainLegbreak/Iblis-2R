#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwMode;                             // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
};

struct D2GameStrc
{
    char unk0x000[0x106];
    uint8_t nVersion;                       // 0x106
};

struct Record_1403AB600
{
    char unk0x000[0x1C0];
};

struct Table_1407D2F30;
struct D2DataTablesStrc
{
    char unk0x0000[0x258];
    Table_1407D2F30* pItemCodes;            // 0x258
    char unk0x0260[0x15C0 - 0x260];
    Record_1403AB600* pItems;               // 0x15C0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

struct D2MonsterEquipmentStrc
{
    unsigned int nItemCode;                 // 0x00
    uint8_t nBodyLoc;                       // 0x04
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey);   // 0x00000001407D2F30
// Arguments 6, 8, 9 and 10 of 0x14032D130 are never read, so the link dropped them, and what the original passed is not known: 0 stands for them.
D2UnitStrc* sub_000000014032D130(D2UnitStrc* pUnit, int nItemId, D2GameStrc* pGame, int nSpawnType, int nQuality, int bNoSockets, int bNoEthereal, int nItemLevel, int nArg9, unsigned int nSeed, unsigned int nItemSeed);   // 0x000000014032D130
int sub_0000000140256330(D2UnitStrc* pUnit);   // 0x0000000140256330
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
bool sub_000000014031C3A0(D2GameStrc* pGame, D2UnitStrc* pMonster, D2UnitStrc* pItem, uint8_t nBodyLoc);   // 0x000000014031C3A0
void sub_000000014032D2F0(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x000000014032D2F0

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline Record_1403AB600* DATATBLS_GetItemRecordFromItemCode(uint8_t nVersion, unsigned int nItemCode, int* pItemId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    int nItemId = sub_00000001407D2F30(pDataTables->pItemCodes, nItemCode);
    *pItemId = nItemId;
    if (nItemId < 0)
        return nullptr;
    return &pDataTables->pItems[nItemId];
}

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->dwItemFlags |= nFlag;
}

// MONSTERAI_CreateAndEquipItem (Iblis-Codex): makes the item of a monster's equipment entry and puts it on the monster.
// 0x00000001403AB600
void sub_00000001403AB600(D2GameStrc* pGame, D2UnitStrc* pMonster, D2MonsterEquipmentStrc* pItemCode, int nItemLevel, int nQuality)
{
    D2_ASSERT(pMonster);
    D2_ASSERT(pMonster->dwUnitType == 1);
    D2_ASSERT(sub_000000014027D6D0(pMonster));
    int nItemId;
    if (!DATATBLS_GetItemRecordFromItemCode(pGame->nVersion, pItemCode->nItemCode, &nItemId))
        return;
    if (!pItemCode->nBodyLoc)
        return;
    D2UnitStrc* pItem = sub_000000014032D130(pMonster, nItemId, pGame, 4, nQuality, 1, 0, nItemLevel, 0, 0, 0);
    if (!pItem)
        return;
    ITEMS_SetItemFlag(pItem, 0x1000);
    const int nDurability = sub_0000000140256330(pItem);
    STATLIST_SetUnitStat(pItem, 72, nDurability, 0);
    if (!sub_000000014031C3A0(pGame, pMonster, pItem, pItemCode->nBodyLoc))
        sub_000000014032D2F0(pGame, pItem);
}
