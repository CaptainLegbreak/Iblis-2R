// Iblis-Codex: INVENTORY_FillItemComponentGfxInfo (Source/D2Common/INVENTORY/Inventory.cpp).
#include "D2Assert.h"
#include <stdint.h>

struct Unit
{
    int nType;                              // 0x000
    int nClassId;                           // 0x004
    char aPad008[0x1B5];
    unsigned char nVersion;                 // 0x1BD
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    unsigned int dwClassId;                 // 0x004
    char aPad008[0x1B5];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_14025BCE0
{
    char aPad00[0x80];
    unsigned int nValueA;                   // 0x80
    char aPad84[0xC];
    unsigned int n90;                       // 0x90
    char aPad94[0x90];
    unsigned char nBodyLoc;                 // 0x124
};
struct Inventory
{
    int signature;                          // 0x00
};
struct Grid
{
    char aPad00[0x18];
    D2UnitStrc** slots;                     // 0x18
};
struct Info;
struct GridInfo;
struct ComponentCode
{
    unsigned int dwCode;                    // 0x00
    int n04;                                // 0x04
};
extern GridInfo g_GridInfo;   // 0x0000000141995918
extern ComponentCode g_0000000141EDB250[];   // 0x0000000141EDB250

void* sub_000000014027D6D0(Unit* pUnitArg);   // 0x000000014027D6D0
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
unsigned short sub_0000000140273EC0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140273EC0
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info);   // 0x0000000140285100
D2UnitStrc* sub_0000000140286B70(Inventory* pInventory);   // 0x0000000140286B70
D2UnitStrc* INVENTORY_GetCompositItem(Inventory* pInventory, unsigned char nComponent);   // 0x0000000140286D50
void sub_0000000140288CB0(unsigned char nVersion);   // 0x0000000140288CB0
void sub_0000000140289020(D2UnitStrc* pUnit, unsigned char* pComponents, unsigned char* pColors, D2UnitStrc* pItem);   // 0x0000000140289020
void* sub_00000001402742C0(D2UnitStrc* pPlayer, D2UnitStrc* pItem, unsigned char* pColor, int nTransType);   // 0x00000001402742C0

__forceinline unsigned short ITEMS_GetTypeFromCode(D2UnitStrc* pItem) { return sub_0000000140273EC0(pItem->nVersion, pItem->dwClassId); }
__forceinline unsigned char ITEMS_GetComponent(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem->dwUnitType == 4);
    Record_14025BCE0* const pRecord = sub_000000014025BCE0(pItem->nVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->nBodyLoc;
}
__forceinline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}

// The body-location item that supplies a graphics component: INVENTORY_GetCompositItem (0x140286D50), inlined for one hand.
__forceinline D2UnitStrc* INVENTORY_GetCompositItemInline(Inventory* pInventory, unsigned char nComponent)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->signature != 0x1020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!pGrid)
        return nullptr;

    D2UnitStrc* pWeapon = sub_0000000140286B70(pInventory);
    for (int i = 0; i < 11; ++i)
    {
        D2UnitStrc* pItem = pGrid->slots[i];
        if (pItem)
        {
            const int nWeaponClass = ITEMS_GetTypeFromCode(pItem);
            if (nWeaponClass == 2 || nWeaponClass == 3 || nWeaponClass == 12)
            {
                if (nComponent == 6)
                {
                    if (pItem != pWeapon)
                        return pItem;
                }
                else if (nComponent == 5 && pItem == pWeapon)
                {
                    return pItem;
                }
            }
            else
            {
                if (ITEMS_GetComponent(pItem) == nComponent)
                    return pItem;
            }
        }
    }
    return nullptr;
}
__forceinline int INVENTORY_FindComponentArrayIndex(unsigned int dwCode, unsigned int dwAltCode, unsigned char nVersion)
{
    sub_0000000140288CB0(nVersion);
    for (unsigned int i = 1; i < 255; ++i)
    {
        if (g_0000000141EDB250[i].dwCode == dwAltCode || g_0000000141EDB250[i].dwCode == dwCode)
            return i;
    }
    return 0;
}

// Fills in one worn item's component and colour in a character's look.
// 0x0000000140289460
void sub_0000000140289460(D2UnitStrc* pUnit, unsigned char* pComponents, unsigned char* pColors, D2UnitStrc* pItem)
{
    Inventory* const pInventory = static_cast<Inventory*>(sub_000000014027D6D0(reinterpret_cast<Unit*>(pUnit)));
    if (!pInventory)
        return;

    D2UnitStrc* const pFirstHand = INVENTORY_GetCompositItemInline(pInventory, 5);
    D2UnitStrc* const pSecondHand = INVENTORY_GetCompositItem(pInventory, 6);
    unsigned int nItemId = -1;
    if (pItem)
        nItemId = pItem->dwClassId;
    Record_14025BCE0* const pRecord = sub_000000014025BCE0(UNITS_GetVersion(pUnit), nItemId);
    D2_ASSERT(pRecord);
    D2_ASSERT(pItem);
    unsigned char nSlot = ITEMS_GetComponent(pItem);
    const unsigned int dwCode = pRecord->nValueA;
    const unsigned int dwAltCode = pRecord->n90;
    const int nCode = INVENTORY_FindComponentArrayIndex(dwCode, dwAltCode, UNITS_GetVersion(pUnit));
    if (!nCode)
    {
        if (nSlot < 16)
        {
            pComponents[nSlot] = 0xFF;
            pColors[nSlot] = 0xFF;
        }
        return;
    }

    if (pItem == pFirstHand)
        nSlot = 5;
    else if (pItem == pSecondHand)
        nSlot = 6;
    else if (nSlot >= 16)
        return;

    pComponents[nSlot] = (unsigned char)nCode;
    sub_0000000140289020(pUnit, pComponents, pColors, pItem);
    if (!sub_00000001402742C0(pUnit, pItem, &pColors[nSlot], 0))
        pColors[nSlot] = 0xFF;
    else
        ++pColors[nSlot];
}
