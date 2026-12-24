#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Inventory;
struct ItemExtra_1400C3330
{
    Inventory* pInventory;                  // 0x00
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x39];
    unsigned char nInvPage;                    // 0x55
    char unk0x56[0x4A];
    ItemExtra_1400C3330 tExtra;             // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x70];
    void* stats;                        // 0x88
    char unk0x90[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char unk0x04[0x3C];
    void* cursor;                      // 0x40
};
struct D2ActiveRoomStrc;
struct ItemEvent_1400C3330
{
    char unk0x00[4];
    int nItemId;                            // 0x04
};
struct ItemPacket_1400C3330
{
    char unk0x00[8];
    unsigned char nMode;                    // 0x08
    char unk0x09[7];
    unsigned char nInvPage;                    // 0x10
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
int INVENTORY_RemoveItem(D2UnitStrc* pItem);   // 0x0000000140284D40
D2UnitStrc* sub_0000000140286B70(Inventory* pInventory);   // 0x0000000140286B70
void sub_0000000140252850(unsigned char nVersion, void* stats);   // 0x0000000140252850
void sub_00000001400BED40(D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMode, int bNew);   // 0x00000001400BED40
void sub_0000000140286E80(Inventory* pInventory, D2UnitStrc* pItem);   // 0x0000000140286E80
void sub_000000014015F290(void* pNew);   // 0x000000014015F290
void sub_00000001400C5930(D2UnitStrc* pUnit);   // 0x00000001400C5930
// iblis: differs the same object under the type this unit uses

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

inline ItemExtra_1400C3330* ITEMS_GetExtra(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return &pItem->pItemData->tExtra;
    return nullptr;
}

inline Inventory* ITEMS_GetInventory(D2UnitStrc* pItem)
{
    ItemExtra_1400C3330* pExtra = ITEMS_GetExtra(pItem);
    return pExtra ? pExtra->pInventory : nullptr;
}

inline void ITEMS_SetPage(D2UnitStrc* pItem, unsigned char nInvPage)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->nInvPage = nInvPage;
}

inline void* INVENTORY_GetCursorItem(Inventory* pInventory)
{
    if (pInventory->signature == 0x1020304)
        return pInventory->cursor;
    return nullptr;
}

// Takes an item out of the player's inventory and puts it on the cursor.
// 0x00000001400C3330
void sub_00000001400C3330(ItemEvent_1400C3330* pEvent, ItemPacket_1400C3330* pPacket)
{
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer)
        return;
    D2UnitStrc* pItem = sub_000000014006DD30(pEvent->nItemId, 4);
    if (!pItem)
        return;
    Inventory* pInventory = (Inventory*)sub_000000014027D6D0(pPlayer);
    D2_ASSERT(pInventory);
    D2_ASSERT(ITEMS_GetInventory(pItem) == pInventory);
    INVENTORY_RemoveItem(pItem);
    if (pPlayer->dwUnitType == 0)
        sub_0000000140286B70((Inventory*)sub_000000014027D6D0(pPlayer));
    if (!ITEMS_CheckItemFlag(pItem, 0x100) && pItem->stats)
        sub_0000000140252850(pItem->tableIndex, pItem->stats);
    const unsigned char nInvPage = pPacket->nInvPage;
    sub_00000001400BED40(pItem, nullptr, 0, 0, pPacket->nMode, 0);
    ITEMS_SetPage(pItem, nInvPage);
    sub_0000000140286E80(pInventory, pItem);
    sub_000000014015F290(INVENTORY_GetCursorItem(pInventory));
    sub_00000001400C5930(pItem);
}
