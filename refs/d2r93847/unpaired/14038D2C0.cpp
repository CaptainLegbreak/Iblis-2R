// 0x000000014038D2C0  Source/D2Common/Inventory/Inventory.cpp
// Adapted from Iblis-Codex INVENTORY_SetBowHandComponents (1.14d 0x0063D930): for a bow or crossbow in hand, sets
// the arrow/bolt quiver component of the two component arrays. D2R takes the unit first, passes the data-table set
// to the record getters and inlines INVENTORY_GetCompositItem (0x1403885E0, verified body).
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
unsigned char sub_000000014036CA10(D2UnitStrc* pItem);   // 0x000000014036CA10
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
int COMPOSIT_GetWeaponClassId(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, int* pWeaponClassId, int nAnimMode, int bUseConvertedMode);   // 0x00000001403B6E00
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
const D2ItemsTxt* DATATBLS_GetItemRecordFromItemCode(unsigned int nDataSet, unsigned int nCode, int* pItemId);   // 0x0000000140314070
int sub_000000014038D540(unsigned char nDataSet, unsigned int nAltCode2, unsigned int nCode);   // 0x000000014038D540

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

// 0x000000014038D2C0
void sub_000000014038D2C0(D2UnitStrc* pUnit, unsigned char* pFirstOutput, unsigned char* pSecondOutput, D2UnitStrc* pItem)
{
#line 4790 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pUnit);
#line 4791 "D2Common\\src\\Inventory\\Inventory.cpp"
    D2_ASSERT(pItem);
    const unsigned char nBodyLoc = sub_000000014036CA10(pItem);
    if (nBodyLoc == 4 || nBodyLoc == 5)
    {
#line 4799 "D2Common\\src\\Inventory\\Inventory.cpp"
        D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, __FILE__, __LINE__);
        int nMode;
        const unsigned int nWeapon = COMPOSIT_GetWeaponClassId(pUnit, pInventory, &nMode, -1, 1);
        const unsigned char nSlot = ITEMS_GetComponent(pItem);
        if (nWeapon == 0x20776278)
        {
            if (nSlot == 5 || nSlot == 6)
            {
                if (pInventory)
                {
                    D2UnitStrc* pEquipped = INVENTORY_GetCompositItem(pInventory, 5);
                    if (pEquipped)
                    {
#line 4814 "D2Common\\src\\Inventory\\Inventory.cpp"
                        D2ItemsTxt* pRecord = DATATBLS_GetItemsTxtRecord(UNITS_GetDataSet(pUnit), UNITS_GetUnitClassId(pEquipped, __FILE__, __LINE__));
#line 4816 "D2Common\\src\\Inventory\\Inventory.cpp"
                        D2_ASSERT(pRecord);
                        const unsigned int nCode = pRecord->dwCode;
                        const unsigned int nAltCode2 = pRecord->dwAltCode2;
                        const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
                        const int nIndex = sub_000000014038D540(nDataSet, nAltCode2, nCode);
                        if (nIndex <= 0)
                        {
                            pFirstOutput[6] = 0xFF;
                            pSecondOutput[6] = 0xFF;
                        }
                        else
                        {
                            pFirstOutput[6] = (unsigned char)nIndex;
                        }
                    }
                    else
                    {
#line 4833 "D2Common\\src\\Inventory\\Inventory.cpp"
                        D2_ASSERT(pEquipped);
                    }
                }
            }
        }
        else if (nWeapon == 0x20776F62)
        {
            if (nSlot == 6)
            {
                int nRecordIndex;
                const D2ItemsTxt* pRecord = DATATBLS_GetItemRecordFromItemCode(UNITS_GetDataSet(pUnit), 0x2074696C, &nRecordIndex);
                if (pRecord)
                {
                    const unsigned int nCode = pRecord->dwCode;
                    const unsigned int nAltCode2 = pRecord->dwAltCode2;
                    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
                    const int nIndex = sub_000000014038D540(nDataSet, nAltCode2, nCode);
                    if (!nIndex)
                    {
                        pFirstOutput[5] = 0xFF;
                        pSecondOutput[5] = 0xFF;
                    }
                    else
                    {
                        pFirstOutput[5] = (unsigned char)nIndex;
                    }
                }
            }
        }
    }
}
