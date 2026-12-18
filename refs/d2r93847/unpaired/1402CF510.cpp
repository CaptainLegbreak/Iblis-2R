// 0x00000001402CF510  D2Client\src\UI\Widgets\AdvancedStashSlotWidget.cpp
// D2R-only (advanced stash). Refreshes the slot's item (+0x608) for the local player: picks the player's
// inventory (shared or personal, as the bank panel says) and moves the item there if it is movable.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryStrc;

struct AdvancedStashSlotWidget
{
    char _unk0x000[0x608];
    D2UnitStrc* pItem;                                 // +0x608
};

int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
bool sub_000000014023B980_IsSharedTab();   // 0x000000014023B980
D2InventoryStrc* sub_000000014046D9C0_GetSharedInventory(D2UnitStrc* pPlayer);   // 0x000000014046D9C0
D2InventoryStrc* sub_000000014046DA50_GetInventory(D2UnitStrc* pPlayer);   // 0x000000014046DA50
unsigned char ITEMMODE_GetAdvancedStashStackCount(D2UnitStrc* pItem);   // 0x000000014046D9A0
void sub_0000000140159B30_MoveItem(D2UnitStrc* pItem, D2InventoryStrc* pInventory, int nFlags);   // 0x0000000140159B30

// 0x00000001402CF510
void sub_00000001402CF510_Refresh(AdvancedStashSlotWidget* pWidget)
{
    D2UnitStrc* pItem = pWidget->pItem;
    D2UnitStrc* pPlayer = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId());
    D2InventoryStrc* pInventory;
    if (!pPlayer)
    {
#line 133 "D2Client\\src\\UI\\Widgets\\AdvancedStashSlotWidget.cpp"
        if ([](...) -> bool
            {
                static D2AssertSite site = { __FILE__, __LINE__, "", "Verification Failed" };
                return D2_ReportAssert(&site);
            }())
            __debugbreak();
        pInventory = nullptr;
    }
    else if (sub_000000014023B980_IsSharedTab())
    {
        pInventory = sub_000000014046D9C0_GetSharedInventory(pPlayer);
    }
    else
    {
        pInventory = sub_000000014046DA50_GetInventory(pPlayer);
    }

    if (ITEMMODE_GetAdvancedStashStackCount(pItem))
    {
        sub_0000000140159B30_MoveItem(pItem, pInventory, 0);
    }
}
