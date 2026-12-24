#include "D2Assert.h"

struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    D2ItemDataStrc* pItemData;              // 0x10
};
struct D2InventoryGridStrc
{
    char unk0x00[0x18];
    D2UnitStrc** ppItems;                   // 0x18
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
};
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x0000000141995918
D2InventoryGridStrc* INVENTORY_GetGrid(D2InventoryStrc* pInventory, int nGrid, GridInfo* pInfo);   // 0x0000000140285100
// iblis: differs the same object under the type this unit uses
int sub_000000014026E900(D2UnitStrc* pItem, D2UnitStrc* pUnit, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7);   // 0x000000014026E900
int sub_000000014026E350(D2UnitStrc* pItem);   // 0x000000014026E350
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
int IsA(void* pItem, int nItemType);   // 0x0000000140273980

inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    D2InventoryGridStrc* pGrid = INVENTORY_GetGrid(pInventory, 0, &g_GridInfo);
    if (!pGrid)
        return nullptr;
    return pGrid->ppItems[nBodyLoc];
}

// 0x000000014031BB60
int sub_000000014031BB60(D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    int nResult = sub_000000014026E900(pItem, pUnit, nullptr, nullptr, nullptr, nullptr, 0);
    if (nResult && sub_000000014026E350(pItem))
    {
        D2InventoryStrc* pInventory = (D2InventoryStrc*)sub_000000014027D6D0(pUnit);
        D2UnitStrc* pOther = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
        if (pOther == pItem)
            pOther = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
        if (!pOther || !IsA(pOther, sub_000000014026E350(pItem)))
            nResult = 0;
    }
    return nResult;
}
