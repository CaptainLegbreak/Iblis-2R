#include "D2Assert.h"
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0x3C];
    struct D2UnitStrc* pCursorItem;         // 0x40
};
struct D2ItemExtraDataStrc
{
    D2InventoryStrc* pParentInv;            // 0x00
};
struct D2ItemDataStrc
{
    char unk0x00[0x55];
    unsigned char nPage;                    // 0x55
    char unk0x56[0xA0 - 0x56];
    D2ItemExtraDataStrc tExtraData;         // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char unk0x0C[0x04];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
struct UnitHashTable_140067470
{
    D2UnitStrc* aUnits[128];                // 0x000
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern bool g_0000000141DDF016;   // 0x0000000141DDF016
D2UnitStrc* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs this unit declares it on its own view of the same types
D2UnitStrc* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs this unit declares it on its own view of the same types
int INVENTORY_RemoveItem(D2UnitStrc* pItem);   // 0x000000014023DD50
void sub_000000014013F110(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x000000014013F110
// iblis: differs this unit declares it on its own view of the same types
void sub_00000001400AE530(D2UnitStrc* pUnit);   // 0x00000001400AE530
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50

static __forceinline D2ItemExtraDataStrc* ITEMS_GetExtraDataFromItem(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4 || !pItem->pItemData)
        return nullptr;
    return &pItem->pItemData->tExtraData;
}

// Takes the item out of the inventory it lies in and puts it on the cursor.
static __forceinline void PutOnCursor(D2InventoryStrc* pInventory, D2UnitStrc* pItem)
{
    if (pInventory)
    {
        D2ItemExtraDataStrc* pExtra = ITEMS_GetExtraDataFromItem(pItem);
        if (pExtra && pExtra->pParentInv == pInventory)
            INVENTORY_RemoveItem(pItem);
    }
    sub_000000014013F110(pInventory, pItem);
}

struct BeltShift_1400AC3B0
{
    int aIds[3];                            // 0x00
    int aFrom[3];                           // 0x0C
    int aTo[3];                             // 0x18
    unsigned int nSlot;                     // 0x24
    int nItem;                              // 0x28

    BeltShift_1400AC3B0(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x00000001400AC3B0
};
int sub_00000001400AE610(D2UnitStrc* p);   // 0x00000001400AE610

struct Widget_14019A7F0
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20(); virtual void Slot28();
    virtual void Slot30(); virtual void Slot38(); virtual void Slot40(); virtual void Slot48(); virtual void Slot50(); virtual void Slot58();
    virtual void Slot60(); virtual void Slot68(); virtual void Slot70(); virtual void Slot78(); virtual void Slot80(); virtual void Slot88();
    virtual void Slot90(); virtual void Slot98(); virtual void SlotA0(); virtual void SlotA8(); virtual void SlotB0(); virtual void SlotB8();
    virtual D2UnitStrc* GetHoveredItem();   // vtable +0xC0
    char unk0x08[0x5C4 - 0x08];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
};

#pragma pack(push, 1)
struct PickFromBelt_14019A7F0
{
    unsigned char nId;                      // 0x00
    int nItem;                              // 0x01
    unsigned char nSlot;                    // 0x05
    struct { int nItem; unsigned char nFrom; unsigned char nTo; } aMoved[3];   // 0x06
};
#pragma pack(pop)

static __forceinline D2UnitStrc* GetCursorItem(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    D2InventoryStrc* pInventory = sub_0000000140236970(pUnit);
    if (!pInventory || pInventory->dwSignature != 0x01020304)
        return nullptr;
    return pInventory->pCursorItem;
}

// Picks the item under the pointer up out of the belt, and tells the server which items move down for it.
// 0x000000014019A7F0
void sub_000000014019A7F0(Widget_14019A7F0* pWidget)
{
    D2UnitStrc* pItem = pWidget->GetHoveredItem();
    if (!pItem)
        return;
    if (GetCursorItem(sub_000000014006B290(g_PlayerIndex)))
        return;
    if (sub_00000001400AE610(pItem))
        return;
    if (g_0000000141DDF016)
    {
        D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
        if (pPlayer)
            PutOnCursor(sub_0000000140236970(pPlayer), pItem);
        return;
    }
    D2UnitStrc* pOwner = nullptr;
    if (pWidget->nUnitId != -1 || pWidget->nUnitType != 6)
        pOwner = sub_0000000140067470(&g_0000000141DCF310[pWidget->nUnitType], pWidget->nUnitId & 0x7F, pWidget->nUnitId, pWidget->nUnitType);
    BeltShift_1400AC3B0 tShift(sub_0000000140236970(pOwner), pItem);
    PickFromBelt_14019A7F0 tPacket;
    tPacket.nId = 0x24;
    tPacket.nItem = tShift.nItem;
    tPacket.nSlot = (unsigned char)tShift.nSlot;
    tPacket.aMoved[0].nItem = tShift.aIds[0];
    tPacket.aMoved[0].nFrom = (unsigned char)tShift.aFrom[0];
    tPacket.aMoved[0].nTo = (unsigned char)tShift.aTo[0];
    tPacket.aMoved[1].nItem = tShift.aIds[1];
    tPacket.aMoved[1].nFrom = (unsigned char)tShift.aFrom[1];
    tPacket.aMoved[1].nTo = (unsigned char)tShift.aTo[1];
    tPacket.aMoved[2].nItem = tShift.aIds[2];
    tPacket.aMoved[2].nFrom = (unsigned char)tShift.aFrom[2];
    tPacket.aMoved[2].nTo = (unsigned char)tShift.aTo[2];
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
    sub_00000001400AE530(pItem);
}
