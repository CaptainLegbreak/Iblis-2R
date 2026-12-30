#include "D2Assert.h"
#include <new>

struct D2ItemExtraStrc
{
    char unk0x00[0x30];
};
struct D2ItemDataStrc
{
    char unk0x00[0xA0];
    D2ItemExtraStrc tExtra;                 // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x1BD - 0x18];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2InventoryGridInfoStrc
{
    unsigned char nGridWidth;               // 0x00
    unsigned char nGridHeight;              // 0x01
    int aData[5];                           // 0x04
};
struct D2InventoryGridStrc
{
    D2UnitStrc* pFirst;                     // 0x00
    D2UnitStrc* pLastItem;                  // 0x08
    unsigned char nGridWidth;               // 0x10
    unsigned char nGridHeight;              // 0x11
    D2UnitStrc** ppItems;                   // 0x18
};
struct D2InventoryGridArray
{
    D2InventoryGridStrc* data;              // 0x00
    size_t size, capacity;
};
struct D2InventoryStrc
{
    unsigned int dwSignature;           // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    char unk0x10[0x10];
    D2InventoryGridArray pGrids;            // 0x20
};
struct D2InventoryRecordStrc
{
    char unk0x00[0x10];
    D2InventoryGridInfoStrc tGrid;          // 0x10
    char unk0x28[0xF0 - 0x28];
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1588];
    D2InventoryRecordStrc* pRecords_15A8;   // 0x1588
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Record_140214DE0
{
    char unk0x000[0x11E];
    unsigned char nWidth;                   // 0x11E
    unsigned char nHeight;                  // 0x11F
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nId);   // 0x0000000140214DE0
int sub_000000014023F090(D2InventoryStrc* pInventory, D2InventoryGridStrc* pGrid, int* pX, int* pY, unsigned char nWidth, unsigned char nHeight);   // 0x000000014023F090
int sub_000000014023F280(D2InventoryGridStrc* grid, int* outX, int* outY, unsigned char width, unsigned char height);   // 0x000000014023F280
int sub_000000014023F390(D2InventoryGridStrc* pInventoryGrid, int* pFreeX, int* pFreeY, unsigned char nItemWidth, unsigned char nItemHeight);   // 0x000000014023F390
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
void sub_00000001402442F0(D2InventoryGridArray*, size_t);   // 0x00000001402442F0
// iblis: differs its definition calls the array type plain Array
struct Allocator_14023E110;
struct AllocatorVTable
{
    void* slot0;
    void* (*Allocate)(Allocator_14023E110*, size_t, size_t);
};
struct Allocator_14023E110
{
    AllocatorVTable* vtable;
};
extern Allocator_14023E110 g_0000000141C1BEE0;   // 0x0000000141C1BEE0
// iblis: differs the allocator object, as in the unit of 0x000000014023E110

__forceinline void Init(D2InventoryGridStrc* grid, const D2InventoryGridInfoStrc* info)
{
    grid->nGridWidth = info->nGridWidth;
    grid->nGridHeight = info->nGridHeight;
    sub_000000014075F1C0();
    size_t count = (size_t)grid->nGridWidth * grid->nGridHeight;
    grid->ppItems = new (g_0000000141C1BEE0.vtable->Allocate(&g_0000000141C1BEE0, count * sizeof(D2UnitStrc*), 8)) D2UnitStrc*[count]();
}

// The body submitted for 0x000000014023E110, here because the caller was compiled knowing it (LTCG).
// 0x000000014023E110
__declspec(noinline) D2InventoryGridStrc* INVENTORY_GetGrid(D2InventoryStrc* inventory, size_t index, const D2InventoryGridInfoStrc* info)
{
    if (inventory->pGrids.size > index)
    {
        auto* grid = inventory->pGrids.data + index;
        if (!info)
        {
            if (!grid->ppItems)
                return nullptr;
        }
        else
        {
            auto value = grid->ppItems;
            if (!value)
                Init(grid, info);
            if (grid->nGridWidth != info->nGridWidth || grid->nGridHeight != info->nGridHeight)
                return nullptr;
        }
        return grid;
    }
    if (!info)
        return nullptr;
    auto* array = &inventory->pGrids;
    sub_00000001402442F0(array, index + 1);
    auto* grid = array->data + array->size - 1;
    Init(array->data + array->size - 1, info);
    return grid;
}

__forceinline void ITEMS_GetDimensions(D2UnitStrc* pItem, unsigned char* pWidth, unsigned char* pHeight)
{
    if (pItem->dwUnitType == 4)
    {
        const int nClassId = pItem->dwClassId;
        Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nItemsTxtVersion, nClassId);
        if (pRecord)
        {
            *pWidth = pRecord->nWidth;
            *pHeight = pRecord->nHeight;
        }
    }
}
__forceinline int UNITS_GetType(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
__forceinline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit) { return pUnit ? pUnit->nItemsTxtVersion : 0; }
__forceinline D2ItemExtraStrc* ITEMS_GetInvData(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return nullptr;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return nullptr;
    return &pItemData->tExtra;
}
__forceinline void DATATBLS_GetInventoryGridInfo(unsigned char nVersion, unsigned int nRecord, D2InventoryGridInfoStrc* pInfo)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    *pInfo = g_aDataTables[nVersion].pDataTables->pRecords_15A8[nRecord].tGrid;
}
// Looks for room in a grid from the top left for a player's inventory and from the other end for any other.
__forceinline int INVENTORY_FindSpace(D2InventoryStrc* pInventory, D2InventoryGridStrc* pGrid, int* pX, int* pY, unsigned char nWidth, unsigned char nHeight)
{
    if (pInventory->pOwner && pInventory->pOwner->dwUnitType == 0)
        return sub_000000014023F280(pGrid, pX, pY, nWidth, nHeight);
    return sub_000000014023F390(pGrid, pX, pY, nWidth, nHeight);
}

// Finds room for an item on a page of an inventory.
// 0x000000014023F460
int sub_000000014023F460(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nInvRecord, int* pX, int* pY, unsigned char nPage)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return 0;
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    if (!ITEMS_GetInvData(pItem))
        return 0;
    unsigned char nHeight;
    unsigned char nWidth;
    ITEMS_GetDimensions(pItem, &nWidth, &nHeight);
    if (nWidth <= 0 || nHeight <= 0)
        return 0;
    D2InventoryGridInfoStrc tInfo;
    DATATBLS_GetInventoryGridInfo(pItem->nItemsTxtVersion, nInvRecord, &tInfo);
    D2InventoryGridStrc* pGrid = INVENTORY_GetGrid(pInventory, nPage + 2, &tInfo);
    if (!pGrid)
        return 0;
    if (nHeight == 1)
        return sub_000000014023F090(pInventory, pGrid, pX, pY, nWidth, nHeight);
    if (nHeight == 3 && nWidth <= 2)
        return INVENTORY_FindSpace(pInventory, pGrid, pX, pY, nWidth, nHeight);
    if (nHeight == 2 && nWidth == 2)
        return INVENTORY_FindSpace(pInventory, pGrid, pX, pY, nWidth, nHeight);
    return INVENTORY_FindSpace(pInventory, pGrid, pX, pY, nWidth, nHeight);
}
