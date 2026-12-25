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
    unsigned char nInvPage;                    // 0x55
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

namespace
{
struct Node_140138B30
{
    Node_140138B30* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
};

struct Set_140138B30
{
    unsigned long long nBuckets;                // 0x00
    Node_140138B30** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_140138B30* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_140138B30** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140138B30* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Whether the hash set holds the 64-bit key.
// 0x0000000140138B30
__declspec(noinline) bool sub_0000000140138B30(const Set_140138B30* pSet, unsigned long long nKey)
{
    return pSet->Find(nKey) != 0;
}

}
struct HashMap_1401406C0;
int sub_00000001401406C0(HashMap_1401406C0* pMap, unsigned long long nKey);   // 0x00000001401406C0
unsigned int sub_00000001401393D0(D2UnitStrc* pUnit);   // 0x00000001401393D0
void sub_000000014015E490();   // 0x000000014015E490
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

struct Widget_1401DFD60
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20(); virtual void Slot28();
    virtual void Slot30(); virtual void Slot38(); virtual void Slot40(); virtual void Slot48(); virtual void Slot50(); virtual void Slot58();
    virtual void Slot60(); virtual void Slot68(); virtual void Slot70(); virtual void Slot78(); virtual void Slot80(); virtual void Slot88();
    virtual void Slot90(); virtual void Slot98(); virtual void SlotA0(); virtual void SlotA8(); virtual void SlotB0(); virtual void SlotB8();
    virtual D2UnitStrc* GetHoveredItem();   // vtable +0xC0
    char unk0x08[0x630 - 0x08];
    unsigned char nInvPage;                    // 0x630
};

#pragma pack(push, 1)
struct Packet3_1401DFD60
{
    unsigned char nId;                      // 0x00
    int n1;                                 // 0x01
    int n2;                                 // 0x05
    int n3;                                 // 0x09
};
struct Packet4_1401DFD60
{
    unsigned char nId;                      // 0x00
    int n1;                                 // 0x01
    int n2;                                 // 0x05
    int n3;                                 // 0x09
    int n4;                                 // 0x0D
};
#pragma pack(pop)

static __forceinline void SendPacket4(unsigned char nId, int n1, int n2, int n3, int n4)
{
    Packet4_1401DFD60 tPacket;
    tPacket.nId = nId;
    tPacket.n1 = n1;
    tPacket.n2 = n2;
    tPacket.n3 = n3;
    tPacket.n4 = n4;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
}
inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}
inline int ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4) return 0xFF; D2ItemDataStrc* p = pItem->pItemData; if (!p) return 0xFF; return p->nInvPage;
}
static __forceinline bool IsSharedTab(Widget_1401DFD60* pWidget)
{
    return sub_0000000140138B30((const Set_140138B30*)g_0000000141E076B0, 0x8D4D18A675312BD4ull) && pWidget->nInvPage == 4;
}
static __forceinline void PickUpLocally(D2UnitStrc* pItem, unsigned char nInvPage)
{
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer && (nInvPage == 0 || nInvPage == 2))
    {
        PutOnCursor(sub_0000000140236970(pPlayer), pItem);
        if (nInvPage == 2)
            sub_000000014015E490();
    }
}

// Picks the item under the pointer up out of the grid.
// 0x00000001401DFD60
void sub_00000001401DFD60(Widget_1401DFD60* pWidget)
{
    D2UnitStrc* pItem = pWidget->GetHoveredItem();
    if (!pItem)
        return;
    if (IsSharedTab(pWidget))
    {
        const int nTab = sub_00000001401406C0((HashMap_1401406C0*)g_0000000141E076B0, 0x8D4D18A675312BD4ull);
        Packet3_1401DFD60 tPacket;
        tPacket.nId = 0x46;
        tPacket.n1 = pItem->dwUnitId;
        tPacket.n2 = nTab;
        tPacket.n3 = sub_00000001401393D0(pItem);
        sub_0000000140120D50(&tPacket, sizeof(tPacket));
        sub_00000001400AE530(pItem);
    }
    else if (g_0000000141DDF016)
    {
        PickUpLocally(pItem, pWidget->nInvPage);
        SOUNDINST_PlaySound(0xEB, nullptr, nullptr, nullptr, false);
    }
    else
    {
        const int nInvPage = ITEMS_GetInvPage(pItem); const int nY = UNITS_GetYPosition(pItem); const int nX = UNITS_GetXPosition(pItem); SendPacket4(0x19, pItem->dwUnitId, nX, nY, nInvPage);
        sub_00000001400AE530(pItem);
    }
}
