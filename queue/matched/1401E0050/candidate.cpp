// iblis: std:c++17
#include <optional>
typedef unsigned char uint8_t;
struct ItemData_1401E0050
{
    char pad00[0x55];
    uint8_t nPage;                          // 0x55
};
struct Unit
{
    int nType;                              // 0x00
    char pad04[0x0C];
    ItemData_1401E0050* pItemData;          // 0x10
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char pad04[0x40 - 0x04];
    Unit* cursor;                           // 0x40
};
struct UnitHashTable_140067470
{
    void* apUnits[128];
};
struct Position_1401B23C0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs this unit declares it on its own view of the same types
void sub_000000014013D2A0(Unit* pItem, Unit* pTarget, unsigned char nAction, unsigned char nPage, bool bFlag, const std::optional<Position_1401B23C0>& tPosition);   // 0x000000014013D2A0
// iblis: differs this unit declares it on its own view of the same types

struct UnitRef_1401E0050
{
    int nUnitId;                            // 0x00
    int nUnitType;                          // 0x04

    __forceinline bool IsNone() const { return nUnitId == -1 && nUnitType == 6; }
    __forceinline Unit* Get() const
    {
        if (nUnitId == -1 && nUnitType == 6)
            return nullptr;
        return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
    }
};
struct Widget_1401E0050
{
    char pad000[0x5C4];
    UnitRef_1401E0050 tUnit;                // 0x5C4
    char pad5CC[0x630 - 0x5CC];
    uint8_t nSlot;                          // 0x630
};
bool sub_00000001401DE3E0(Widget_1401E0050* pWidget);   // 0x00000001401DE3E0

static __forceinline Unit* CursorOf(Inventory* pInventory)
{
    if (!pInventory) return nullptr; if (((Inventory*)pInventory)->signature != 0x1020304) return nullptr; return ((Inventory*)pInventory)->cursor;
}
static __forceinline Unit* GetCursorItem()
{
    Unit* const pPlayer = sub_000000014006B290(g_PlayerIndex);
    return pPlayer ? CursorOf((Inventory*)sub_0000000140236970(pPlayer)) : nullptr;
}
static __forceinline uint8_t ITEMS_GetPage(const Unit* pItem)
{
    if (!pItem || pItem->nType != 4 || !pItem->pItemData)
        return 0xFF;
    return pItem->pItemData->nPage;
}

// Puts the item on the cursor into the widget's slot of its unit.
// 0x00000001401E0050
void sub_00000001401E0050(Widget_1401E0050* pWidget)
{
    if (sub_00000001401DE3E0(pWidget))
        return;
    Unit* const pItem = GetCursorItem();
    const std::optional<Position_1401B23C0> tNone; const uint8_t nPage = ITEMS_GetPage(pItem);
    sub_000000014013D2A0(pItem, pWidget->tUnit.Get(), pWidget->nSlot, nPage, false, tNone);
}
