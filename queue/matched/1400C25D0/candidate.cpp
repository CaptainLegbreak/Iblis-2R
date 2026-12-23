#include "D2Assert.h"
#include <stddef.h>

struct Unit;
struct Inventory;
struct ItemData
{
    char pad00[0x18];
    unsigned int flags;                    // 0x18
    char pad1C[0xA0 - 0x1C];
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

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
unsigned long long sub_0000000140279890(Unit* pItem, const void* pData, unsigned long long nSize, int bSave, void* pUnused,
                                        int nVersion, int* pError);   // 0x0000000140279890
void sub_000000014006EE70(unsigned int dwUnitId, int nUnitType);   // 0x000000014006EE70
// iblis: differs this caller passes the unit type as a full dword in EDX, as the enum it is
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
Inventory* GetPlayerData(Unit* pUnit);   // 0x000000014027D6D0
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140284D40(Unit* pItem);   // 0x0000000140284D40
void sub_000000014015F290(void* pNew);   // 0x000000014015F290
void sub_00000001400C5930(Unit* pUnit);   // 0x00000001400C5930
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
        sub_0000000140284D40(pInventory->cursor);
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
    sub_0000000140279890(pItem, pData, nSize, 0, nullptr, 0x69, &nError);
    return nError == 0;
}

// ITEM_UpdateItemFromPacket (Iblis-Codex 0x004C3B30, Source/D2Client/UNIT/Item.cpp).
// 0x00000001400C25D0
void sub_00000001400C25D0(const Packet9C* pPacket)
{
    const unsigned long long nSize = pPacket->nPacketSize - 8;
    Unit* pItem = sub_000000014006DD30(pPacket->nItemId, 4);
    if (!Decode(pItem, pPacket->aData, nSize))
    {
        sub_000000014006EE70(pPacket->nItemId, 4);
        return;
    }
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    D2_ASSERT(pPlayer);
    Inventory* pInventory = GetPlayerData(pPlayer);
    D2_ASSERT(pInventory);
    if (!(GetFlags(pItem) & 8))
    {
        ClearCursorItem(pInventory);
        sub_000000014015F290(GetCursorItem(pInventory));
    }
    Unit* pCursor = GetCursorItem(pInventory);
    if (pCursor)
        sub_00000001400C5930(pCursor);
}
