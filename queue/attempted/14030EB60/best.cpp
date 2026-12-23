// From Iblis-Codex PLAYER_CreateStartItem (1.14d 0x00534D60, Source/D2Game/PLAYER/Player.cpp), as D2R has it:
// each start item stack gets its flag and its quantity or durability, then goes to the belt or the inventory.
#include "D2Assert.h"

struct Unit357E70;
struct D2CharStatsTxt;
struct Table_1407D2F30;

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
    char unk0x0[0x258];
    Table_1407D2F30* pItemsLinker;          // 0x258
    char unk0x260[0x1360];
    D2ItemsTxt* pItemsTxt;                  // 0x15C0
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

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
int sub_0000000140256330(D2UnitStrc* pUnit);   // 0x0000000140256330
int IsA(D2UnitStrc* pItem, int nItemType);   // 0x0000000140273980
D2UnitStrc* PLAYER_CreateStartItemStack(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2CharStatsTxt* pCharStatsTxt, D2StartItemStrc* pStartItem, int nCount, int nItemId);   // 0x000000014030E910
D2InventoryPlaceStrc* sub_000000014031A300(D2InventoryPlaceStrc* pPlace, D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x000000014031A300
bool sub_000000014031A990(void*,Unit357E70*,void*,int,bool); // 0x000000014031A990
void sub_000000014032D2F0(D2GameStrc* game,D2UnitStrc* item);   // 0x000000014032D2F0
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey);   // 0x00000001407D2F30

// The helpers below have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2ItemsTxt* DATATBLS_GetItemRecordFromItemCode(unsigned char nVersion, unsigned int dwCode, int* pItemId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    const int nItemId = sub_00000001407D2F30(pDataTables->pItemsLinker, dwCode);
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

// 0x000000014030EB60
void PLAYER_CreateStartItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2CharStatsTxt* pCharStatsTxt, int nCount, D2StartItemStrc* pStartItem)
{
    int nItemId;
    if (!DATATBLS_GetItemRecordFromItemCode(pGame->nItemsTxtVersion, pStartItem->dwItemCode, &nItemId))
        return;

    for (int i = 0; i < pStartItem->nItemCount; ++i)
    {
        D2UnitStrc* pItem = PLAYER_CreateStartItemStack(pGame, pPlayer, pCharStatsTxt, pStartItem, nCount, nItemId);
        ITEMS_SetItemFlag(pItem, 0x20000);
        int nItemGUID = !pItem ? -1 : pItem->dwUnitId;

        if (IsA(pItem, 5))
            STATLIST_SetUnitStat(pItem, 70, 250, 0);
        else
            STATLIST_SetUnitStat(pItem, 72, sub_0000000140256330(pItem), 0);

        D2InventoryPlaceStrc tPlace;
        sub_000000014031A300(&tPlace, pGame, pPlayer, pItem);
        if (!tPlace.bFound || !sub_000000014031A990(pPlayer, (Unit357E70*)&tPlace, &nItemGUID, 1, false))
            sub_000000014032D2F0(pGame, pItem);
    }
}
