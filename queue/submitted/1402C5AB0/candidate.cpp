// From Iblis-Codex PLAYER_CreateStartItem (1.14d 0x00534D60, Source/D2Game/PLAYER/Player.cpp), as D2R has it:
// each start item stack gets its flag and its quantity or durability, then goes to the belt or the inventory.
#include "D2Assert.h"

struct Unit357E70;
struct D2CharStatsTxt;
struct Table_140761FF0;

struct D2StartItemStrc
{
    unsigned int dwItemCode;                // 0x00
    unsigned char nBodyLoc;                 // 0x04
    unsigned char nItemCount;               // 0x05
};

struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char unk0x0C[0x4];
    D2ItemDataStrc* pItemData;              // 0x10
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2ItemsTxt
{
    char data[0x1C0];
};

struct D2DataTablesStrc
{
    char unk0x0[0x220];
    Table_140761FF0* pItemCodes;          // 0x220
    char unk0x228[0x1378];
    D2ItemsTxt* pItemsTxt;                  // 0x15A0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

struct D2InventoryPlaceStrc
{
    char aData[0x10];                       // 0x00
    bool bFound;                            // 0x10
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
int sub_000000014020FB70(D2UnitStrc* pUnit);   // 0x000000014020FB70
int ITEMSIsA(D2UnitStrc* pItem, int nItemType);   // 0x000000014022CD00
// iblis: differs the item is UNIT there and D2UnitStrc here, the name of the same record in this unit
D2UnitStrc* PLAYER_CreateStartItemStack(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2CharStatsTxt* pCharStatsTxt, D2StartItemStrc* pStartItem, int nCount, int nItemId);   // 0x00000001402C5860
D2InventoryPlaceStrc* sub_00000001402D0D30(D2InventoryPlaceStrc* pPlace, D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x00000001402D0D30
// iblis: differs the result is OptionalPosition there and D2InventoryPlaceStrc here, the same record
// noalias (non-original): link-time code generation knew that this callee leaves the caller's locals and fields alone.
__declspec(noalias) bool sub_00000001402D13C0(void*,Unit357E70*,void*,int,bool); // 0x00000001402D13C0
void sub_00000001402E4020(D2GameStrc* game,D2UnitStrc* item);   // 0x00000001402E4020
int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey);   // 0x0000000140761FF0

// The helpers below have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2ItemsTxt* DATATBLS_GetItemRecordFromItemCode(unsigned char nVersion, unsigned int dwCode, int* pItemId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    const int nItemId = sub_0000000140761FF0(pDataTables->pItemCodes, dwCode);
    *pItemId = nItemId;
    if (nItemId < 0)
        return nullptr;
    return &pDataTables->pItemsTxt[nItemId];
}

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->dwItemFlags |= dwFlag;
}

// 0x00000001402C5AB0
void PLAYER_CreateStartItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2CharStatsTxt* pCharStatsTxt, int nCount, D2StartItemStrc* pStartItem)
{
    int nItemId;
    if (!DATATBLS_GetItemRecordFromItemCode(pGame->nItemsTxtVersion, pStartItem->dwItemCode, &nItemId))
        return;

    for (int i = 0; i < pStartItem->nItemCount; ++i)
    {
        D2UnitStrc* pItem = PLAYER_CreateStartItemStack(pGame, pPlayer, pCharStatsTxt, pStartItem, nCount, nItemId);
        int nItemGUID = !pItem ? -1 : pItem->dwUnitId;
        ITEMS_SetItemFlag(pItem, 0x20000);

        if (ITEMSIsA(pItem, 5))
            STATLIST_SetUnitStat(pItem, 70, 250, 0);
        else
            STATLIST_SetUnitStat(pItem, 72, sub_000000014020FB70(pItem), 0);

        D2InventoryPlaceStrc tPlace;
        sub_00000001402D0D30(&tPlace, pGame, pPlayer, pItem);
        if (!tPlace.bFound || !sub_00000001402D13C0(pPlayer, (Unit357E70*)&tPlace, &nItemGUID, 1, false))
            sub_00000001402E4020(pGame, pItem);
    }
}
