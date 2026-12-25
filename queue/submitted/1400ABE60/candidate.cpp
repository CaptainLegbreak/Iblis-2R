#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Inventory;
struct ItemExtra_1400ABE60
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
    ItemExtra_1400ABE60 tExtra;             // 0xA0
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
struct ItemEvent_1400ABE60
{
    char unk0x00[4];
    int nItemId;                            // 0x04
};
struct ItemPacket_1400ABE60
{
    char unk0x00[8];
    unsigned char nMode;                    // 0x08
    char unk0x09[7];
    unsigned char nInvPage;                    // 0x10
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
struct Unit;
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
D2UnitStrc* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is the old build's
inline D2UnitStrc* CLIENT_GetUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
int INVENTORY_RemoveItem(D2UnitStrc* pItem);   // 0x000000014023DD50
D2UnitStrc* sub_000000014023FBB0(Inventory* pInventory);   // 0x000000014023FBB0
void sub_000000014020D2B0(unsigned char nVersion, void* stats);   // 0x000000014020D2B0
void sub_00000001400A7B50(D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMode, int bNew);   // 0x00000001400A7B50
void sub_000000014023FEC0(Inventory* pInventory, D2UnitStrc* pItem);   // 0x000000014023FEC0
void sub_0000000140133D30(void* pNew);   // 0x0000000140133D30
void sub_00000001400AE410(D2UnitStrc* pUnit);   // 0x00000001400AE410
// iblis: differs the same object under the type this unit uses

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

inline ItemExtra_1400ABE60* ITEMS_GetExtra(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return &pItem->pItemData->tExtra;
    return nullptr;
}

inline Inventory* ITEMS_GetInventory(D2UnitStrc* pItem)
{
    ItemExtra_1400ABE60* pExtra = ITEMS_GetExtra(pItem);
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
// 0x00000001400ABE60
void sub_00000001400ABE60(ItemEvent_1400ABE60* pEvent, ItemPacket_1400ABE60* pPacket)
{
    D2UnitStrc* pPlayer = reinterpret_cast<D2UnitStrc*>(sub_000000014006B290(g_PlayerIndex));
    if (!pPlayer)
        return;
    D2UnitStrc* pItem = CLIENT_GetUnit(pEvent->nItemId, 4);
    if (!pItem)
        return;
    Inventory* pInventory = (Inventory*)sub_0000000140236970(pPlayer);
    D2_ASSERT(pInventory);
    D2_ASSERT(ITEMS_GetInventory(pItem) == pInventory);
    INVENTORY_RemoveItem(pItem);
    if (pPlayer->dwUnitType == 0)
        sub_000000014023FBB0((Inventory*)sub_0000000140236970(pPlayer));
    if (!ITEMS_CheckItemFlag(pItem, 0x100) && pItem->stats)
        sub_000000014020D2B0(pItem->tableIndex, pItem->stats);
    const unsigned char nInvPage = pPacket->nInvPage;
    sub_00000001400A7B50(pItem, nullptr, 0, 0, pPacket->nMode, 0);
    ITEMS_SetPage(pItem, nInvPage);
    sub_000000014023FEC0(pInventory, pItem);
    sub_0000000140133D30(INVENTORY_GetCursorItem(pInventory));
    sub_00000001400AE410(pItem);
}
