#include "D2Assert.h"
#include <stddef.h>

struct Unit;
struct Inventory;
struct ItemData
{
    char pad00[0x18];
    unsigned int flags;                    // 0x18
    char pad1C[0x84];
    int tExtra;                             // 0xA0
};
struct Unit
{
    int type;                              // 0x00
    char pad04[0x0C];
    ItemData* pItemData;                    // 0x10
};
struct Inventory
{
    unsigned int signature;                // 0x00
    char pad04[0x3C];
    Unit* cursor;                          // 0x40
};
struct Packet9C
{
    unsigned char nPacketId;                // 0x00
    unsigned char nAction;                  // 0x01
    unsigned char nPacketSize;              // 0x02
    unsigned char nUnk03;                   // 0x03
    int nItemId;                            // 0x04
    unsigned char aData[1];                 // 0x08
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
struct UnitHashTable_140067470
{
    Unit* apFirst[128];
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the bucket is found at the caller, as the image has it
void CUNIT_RemoveClientSideUnit(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
// iblis: differs the bucket is found at the caller, as the image has it
inline Unit* GetUnit(int nUnitId, int nUnitType) { return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType); }
unsigned long long sub_0000000140232AF0(Unit* pItem, const void* pData, unsigned long long nSize, int bSave, void* pUnused,
                                        int nVersion, int* pError);   // 0x0000000140232AF0
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
Inventory* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
// iblis: differs the same object, seen through the types this unit names
struct D2UnitStrc;
int INVENTORY_RemoveItem(D2UnitStrc* pItem);   // 0x000000014023DD50
void sub_0000000140133D30(void* pNew);   // 0x0000000140133D30
void sub_00000001400AE410(Unit* pUnit);   // 0x00000001400AE410
// iblis: differs the same object, seen through the types this unit names

inline int* GetExtra(Unit* pItem)
{
    if (!pItem || pItem->type != 4 || !pItem->pItemData)
        return nullptr;
    return &pItem->pItemData->tExtra;
}
inline Unit* GetCursorItem(Inventory* pInventory)
{
    if (!pInventory || pInventory->signature != 0x1020304)
        return nullptr;
    return pInventory->cursor;
}
inline void ClearCursorItem(Inventory* pInventory)
{
    if (!pInventory || pInventory->signature != 0x1020304)
        return;
    if (GetExtra(pInventory->cursor))
        INVENTORY_RemoveItem(reinterpret_cast<D2UnitStrc*>(pInventory->cursor));
}
inline unsigned int GetFlags(Unit* pItem)
{
    if (pItem && pItem->type == 4 && pItem->pItemData)
        return pItem->pItemData->flags;
    return 0;
}

inline bool Decode(Unit* pItem, const unsigned char* pData, unsigned long long nSize)
{
    int nError;
    sub_0000000140232AF0(pItem, pData, nSize, 0, pItem, 0x69, &nError);   // the fifth argument is not read; its value is not known
    return nError == 0;
}

// ITEM_UpdateItemFromPacket (Iblis-Codex 0x004C3B30, Source/D2Client/UNIT/Item.cpp).
// 0x00000001400AB230
void sub_00000001400AB230(const Packet9C* pPacket)
{
    const unsigned long long nSize = pPacket->nPacketSize - 8;
    Unit* pItem = GetUnit(pPacket->nItemId, 4);
    if (!Decode(pItem, pPacket->aData, nSize))
    {
        CUNIT_RemoveClientSideUnit(&g_0000000141DCF310[4], pPacket->nItemId & 0x7F, pPacket->nItemId, 4);
        return;
    }
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    D2_ASSERT(pPlayer);
    Inventory* pInventory = sub_0000000140236970(pPlayer);
    D2_ASSERT(pInventory);
    if (!(GetFlags(pItem) & 8))
    {
        ClearCursorItem(pInventory);
        sub_0000000140133D30(GetCursorItem(pInventory));
    }
    Unit* pCursor = GetCursorItem(pInventory);
    if (pCursor)
        sub_00000001400AE410(pCursor);
}
