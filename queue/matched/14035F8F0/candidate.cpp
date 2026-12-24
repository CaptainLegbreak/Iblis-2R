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

struct Record_14035F8F0
{
    char unk0x000[0x1C0];
};

struct Table_140761FF0;
struct D2DataTablesStrc
{
    char unk0x0000[0x220];
    Table_140761FF0* pItemCodes;            // 0x220
    char unk0x0260[0x15A0 - 0x228];
    Record_14035F8F0* pItems;               // 0x15A0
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

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey);   // 0x0000000140761FF0
// Arguments 6, 8, 9 and 10 of 0x1402E3E60 are never read, so the link dropped them, and what the original passed is not known: 0 stands for them.
D2UnitStrc* D2GAME_CreateItemUnit(D2UnitStrc* pUnit, int nItemId, D2GameStrc* pGame, int nSpawnType, int nQuality, int bNoSockets, int bNoEthereal, int nItemLevel, int nArg9, unsigned int nSeed, unsigned int nItemSeed);   // 0x00000001402E3E60
int sub_000000014020FB70(D2UnitStrc* pUnit);   // 0x000000014020FB70
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
bool sub_00000001402D2910(D2GameStrc* pGame, D2UnitStrc* pMonster, D2UnitStrc* pItem, uint8_t nBodyLoc);   // 0x00000001402D2910
void sub_00000001402E4020(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E4020

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline Record_14035F8F0* DATATBLS_GetItemRecordFromItemCode(uint8_t nVersion, unsigned int nItemCode, int* pItemId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    int nItemId = sub_0000000140761FF0(pDataTables->pItemCodes, nItemCode);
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
// 0x000000014035F8F0
void sub_000000014035F8F0(D2GameStrc* pGame, D2UnitStrc* pMonster, D2MonsterEquipmentStrc* pItemCode, int nItemLevel, int nQuality)
{
    D2_ASSERT(pMonster);
    D2_ASSERT(pMonster->dwUnitType == 1);
    D2_ASSERT(sub_0000000140236970(pMonster));
    int nItemId;
    if (!DATATBLS_GetItemRecordFromItemCode(pGame->nVersion, pItemCode->nItemCode, &nItemId))
        return;
    if (!pItemCode->nBodyLoc)
        return;
    D2UnitStrc* pItem = D2GAME_CreateItemUnit(pMonster, nItemId, pGame, 4, nQuality, 1, 0, nItemLevel, 0, 0, 0);
    if (!pItem)
        return;
    ITEMS_SetItemFlag(pItem, 0x1000);
    const int nDurability = sub_000000014020FB70(pItem);
    STATLIST_SetUnitStat(pItem, 72, nDurability, 0);
    if (!sub_00000001402D2910(pGame, pMonster, pItem, pItemCode->nBodyLoc))
        sub_00000001402E4020(pGame, pItem);
}
