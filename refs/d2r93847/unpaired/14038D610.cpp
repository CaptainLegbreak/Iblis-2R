// 0x000000014038D610  Source/D2Common/Inventory/Inventory.cpp
// Adapted from Iblis-Codex INVENTORY_FillItemComponentGfxInfo (1.14d 0x0063DA70): writes an equipped item's
// component graphics index (and its colour) into the two component arrays; hands get slots 5/6 and the bow quiver
// is set by 0x14038D2C0. D2R reads the inventory through UNITS_GetInventory, passes the data-table set and inlines
// INVENTORY_GetCompositItem (0x1403885E0, verified body) and the component-table lookup (0x14038D540).
#include "D2Assert.h"

struct D2InventoryGridInfo;

struct D2UnitStrc;

struct D2InventoryStrc
{
    int dwSignature;                                 // +0x00
};

struct D2InventoryGridStrc
{
    char _unk0x00[0x18];
    D2UnitStrc** ppItems;                            // +0x18
};

struct D2ItemsTxt
{
    char _unk0x00[0x80];
    unsigned int dwCode;                             // +0x80
    char _unk0x84[0xC];
    unsigned int dwAltCode2;                         // +0x90
};

extern D2InventoryGridInfo gBodyLocInventoryGridInfo; // 0x000000014237B620
// iblis: differs the tree names this record D2InventoryGridInfoStrc for the global and D2InventoryGridInfo in INVENTORY_GetGrid; one type here

D2InventoryGridStrc* INVENTORY_GetGrid(D2InventoryStrc* pInventory, int nGrid, const D2InventoryGridInfo* pInfo); // 0x000000014038B070
D2UnitStrc* INVENTORY_GetLeftHandWeapon(D2InventoryStrc* pInventory);   // 0x0000000140387690
unsigned short ITEMS_GetTypeFromCode(D2UnitStrc* pItem);   // 0x00000001403731F0
unsigned char ITEMS_GetComponent(D2UnitStrc* pItem);   // 0x000000014036F000
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110

void sub_000000014038AE10(unsigned char nDataSet);   // 0x000000014038AE10
void sub_000000014038D2C0(D2UnitStrc* pUnit, unsigned char* pFirstOutput, unsigned char* pSecondOutput, D2UnitStrc* pItem);   // 0x000000014038D2C0
D2UnitStrc* sub_00000001403710D0(D2UnitStrc* pUnit, D2UnitStrc* pItem, unsigned char* pColor, int nUnused);   // 0x00000001403710D0

struct D2ComponentEntryStrc
{
    unsigned int dwCode;                             // +0x00
    unsigned int dwUnused;                           // +0x04
};

extern D2ComponentEntryStrc gComponentTable[256];   // 0x0000000142A9B4F0

// 0x000000014038D540
int sub_000000014038D540(unsigned char nDataSet, unsigned int nAltCode2, unsigned int nCode)
{
    sub_000000014038AE10(nDataSet);
    for (unsigned int nIndex = 1; nIndex < 0xFF; ++nIndex)
    {
        const unsigned int dwCode = gComponentTable[nIndex].dwCode;
        if (dwCode == nAltCode2 || dwCode == nCode)
        {
            return nIndex;
        }
    }
    return 0;
}

// 0x00000001403885E0
D2UnitStrc* INVENTORY_GetCompositItem(D2InventoryStrc* pInventory, unsigned char nComponent)
{
#line 2327 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pInventory);
    if (!pInventory)
    {
        return nullptr;
    }

#line 2337 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pInventory->dwSignature == 0x1020304);
    if (pInventory->dwSignature != 0x1020304)
    {
        return nullptr;
    }

    D2InventoryGridStrc* pInventoryGrid = INVENTORY_GetGrid(pInventory, 0, &gBodyLocInventoryGridInfo);
    if (!pInventoryGrid)
    {
        return nullptr;
    }

    D2UnitStrc* pLeftHandItem = INVENTORY_GetLeftHandWeapon(pInventory);
    for (int i = 0; i < 11; ++i)
    {
        D2UnitStrc* pItem = pInventoryGrid->ppItems[i];
        if (pItem)
        {
            const int nWeaponClass = ITEMS_GetTypeFromCode(pItem);
            if (nWeaponClass == 2 || nWeaponClass == 3 || nWeaponClass == 12)
            {
                if (nComponent == 6)
                {
                    if (pItem != pLeftHandItem)
                    {
                        return pItem;
                    }
                }
                else if (nComponent == 5 && pItem == pLeftHandItem)
                {
                    return pItem;
                }
            }
            else
            {
                if (ITEMS_GetComponent(pItem) == nComponent)
                {
                    return pItem;
                }
            }
        }
    }

    return nullptr;
}

// 0x000000014038D610
void sub_000000014038D610(D2UnitStrc* pUnit, unsigned char* pFirstOutput, unsigned char* pSecondOutput, D2UnitStrc* pItem)
{
#line 4866 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, __FILE__, __LINE__);
    if (pInventory)
    {
        D2UnitStrc* pFirstHand = INVENTORY_GetCompositItem(pInventory, 5);
        D2UnitStrc* pSecondHand = INVENTORY_GetCompositItem(pInventory, 6);
#line 4873 "D2Common\\src\\Inventory\\Inventory.cpp"
        D2ItemsTxt* pRecord = DATATBLS_GetItemsTxtRecord(UNITS_GetDataSet(pUnit), UNITS_GetUnitClassId(pItem, __FILE__, __LINE__));
#line 4875 "D2Common\\src\\Inventory\\Inventory.cpp"
        D2_ASSERT(pRecord);
        unsigned char nSlot = ITEMS_GetComponent(pItem);
        const unsigned int nCode = pRecord->dwCode;
        const unsigned int nAltCode2 = pRecord->dwAltCode2;
        const int nIndex = sub_000000014038D540(UNITS_GetDataSet(pUnit), nAltCode2, nCode);
        if (!nIndex)
        {
            if (nSlot < 0x10)
            {
                pFirstOutput[nSlot] = 0xFF;
                pSecondOutput[nSlot] = 0xFF;
            }
        }
        else
        {
            if (pItem == pFirstHand)
            {
                nSlot = 5;
            }
            else if (pItem == pSecondHand)
            {
                nSlot = 6;
            }
            else if (nSlot >= 0x10)
            {
                return;
            }

            pFirstOutput[nSlot] = (unsigned char)nIndex;
            sub_000000014038D2C0(pUnit, pFirstOutput, pSecondOutput, pItem);
            if (!sub_00000001403710D0(pUnit, pItem, &pSecondOutput[nSlot], 0))
            {
                pSecondOutput[nSlot] = 0xFF;
            }
            else
            {
                ++pSecondOutput[nSlot];
            }
        }
    }
}
