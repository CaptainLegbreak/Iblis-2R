// 0x00000001401C7DE0  Source/D2Client/Unit/Item.cpp
// Adapted from Iblis-Codex's ITEM_RemoveBodyItem (1.14d, Source/D2Client/Unit/Item.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryStrc;

D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
unsigned char sub_000000014036CA10(D2UnitStrc* pItem);   // 0x000000014036CA10
void INVENTORY_UpdateWeaponGUIDOnRemoval(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x0000000140389F00
unsigned char UNITS_GetItemComponentId(D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x000000014034BA80
void GFX_ClearGfxBytes(D2UnitStrc* pUnit, unsigned char nComponent);   // 0x0000000140152140
void INVENTORY_GetSecondWieldingWeapon(D2UnitStrc* pPlayer, D2InventoryStrc* pInventory, D2UnitStrc** ppItem, int nBodyLoc);   // 0x0000000140385AE0
D2UnitStrc* INVENTORY_RemoveItemFromInventory(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x0000000140389820
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2UnitStrc* INVENTORY_GetLeftHandWeapon(D2InventoryStrc* pInventory);   // 0x0000000140387690
int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int nLine, const char* szFile);   // 0x000000014036E2D0
void STATLIST_ExpireUnitStatlist(D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001402F8290
void sub_0000000140078D20_DeleteLock(D2InventoryStrc* pInventory, int nBodyLoc);   // 0x0000000140078D20
// iblis: differs the call passes the inventory and the body location (an identical-code-folded empty body)
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void CUNIT_RemoveClientSideUnit(int nUnitId, int nUnitType);   // 0x000000014009B290

// 0x00000001401C7DE0
void ITEM_RemoveBodyItem(D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
#line 1950 "D2Client\\src\\Unit\\Item.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, __FILE__, __LINE__);
    const int nBodyLoc = sub_000000014036CA10(pItem);
    if (nBodyLoc == 4 || nBodyLoc == 5)
    {
        INVENTORY_UpdateWeaponGUIDOnRemoval(pInventory, pItem);
        GFX_ClearGfxBytes(pUnit, UNITS_GetItemComponentId(pUnit, pItem));
        INVENTORY_GetSecondWieldingWeapon(pUnit, pInventory, &pItem, nBodyLoc);
    }

    D2UnitStrc* pRemoved = INVENTORY_RemoveItemFromInventory(pInventory, pItem);
    if (pRemoved)
    {
        if (pUnit)
        {
            if (UNITS_GetUnitType(pUnit) == 0)
            {
#line 213 "D2Client\\src\\Unit\\Item.cpp"
                INVENTORY_GetLeftHandWeapon(UNITS_GetInventory(pUnit, __FILE__, __LINE__));
            }

#line 217 "D2Client\\src\\Unit\\Item.cpp"
            if (!ITEMS_CheckItemFlag(pRemoved, 0x100, __LINE__, __FILE__))
            {
                STATLIST_ExpireUnitStatlist(pUnit, pRemoved);
            }
        }

        sub_0000000140078D20_DeleteLock(pInventory, nBodyLoc);
    }

    const int nUnitType = UNITS_GetUnitType(pItem);
#line 1968 "D2Client\\src\\Unit\\Item.cpp"
    const int nUnitId = UNITS_GetUnitId(pItem, __FILE__, __LINE__);
    CUNIT_RemoveClientSideUnit(nUnitId, nUnitType);
}
