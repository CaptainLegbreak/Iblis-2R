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
struct GridInfo
{
    unsigned char width;                    // 0x00
    unsigned char height;                   // 0x01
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
struct Record_140214DE0
{
    char unk0x000[0x11E];
    unsigned char nWidth;                   // 0x11E
    unsigned char nHeight;                  // 0x11F
    char unk0x120[0x12E - 0x120];
    short wType;                            // 0x12E
    char unk0x130[0x140 - 0x130];
    unsigned char nBelt;                    // 0x140
    unsigned char nAutoBelt;                // 0x141
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nId);   // 0x0000000140214DE0
struct ItemTypeRecord
{
    char unk0x00[0x17];
    unsigned char field_17;                 // 0x17
};
ItemTypeRecord* sub_0000000140226B90(unsigned char nVersion, int nId);   // 0x0000000140226B90
struct Record
{
    int nUnk0x00;                           // 0x00
    unsigned char nBoxes;                   // 0x04
    int aBoxes[70];                         // 0x08
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1558];
    Record* pRecords1578;                  // 0x1558
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
// The verified body, here because the link knew what it does with the record.
// 0x0000000140297AD0
__declspec(noinline) void sub_0000000140297AD0(unsigned char version, int id, void* unused, Record* output)
{
    D2_ASSERT(version >= 1 && version <= 3);
    *output = g_aDataTables[version].pDataTables->pRecords1578[id];
}
int sub_0000000140228D50(D2UnitStrc* pArg1, D2UnitStrc* pArg2);   // 0x0000000140228D50
// iblis: differs the same units under the type this function uses
extern GridInfo g_GridInfo;   // 0x00000001418A6950
extern GridInfo g_BeltGridInfo;   // 0x00000001418A6938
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


__forceinline void Init(D2InventoryGridStrc* grid, const GridInfo* info)
{
    grid->nGridWidth = info->width;
    grid->nGridHeight = info->height;
    sub_000000014075F1C0();
    size_t count = (size_t)grid->nGridWidth * grid->nGridHeight;
    grid->ppItems = new (g_0000000141C1BEE0.vtable->Allocate(&g_0000000141C1BEE0, count * sizeof(D2UnitStrc*), 8)) D2UnitStrc*[count]();
}

// The body submitted for 0x000000014023E110, here because the caller was compiled knowing it (LTCG).
// 0x000000014023E110
__declspec(noinline) D2InventoryGridStrc* INVENTORY_GetGrid(D2InventoryStrc* inventory, size_t index, const GridInfo* info)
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
            if (grid->nGridWidth != info->width || grid->nGridHeight != info->height)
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
__forceinline bool ITEMS_IsBeltable(D2UnitStrc* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    ItemTypeRecord* pType = sub_0000000140226B90(pItem->nItemsTxtVersion, pRecord->wType);
    return pType && pType->field_17; 
}
__forceinline int ITEMS_GetBeltType(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem->dwUnitType == 4);
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->nBelt;
}

// The kind of belt worn; 2 is the sash of a player without one.
__forceinline int INVENTORY_GetBeltType(D2InventoryStrc* pInventory)
{
    if (pInventory->dwSignature != 0x1020304)
        return 2;
    D2InventoryGridStrc* pGrid = INVENTORY_GetGrid(pInventory, 0, &g_GridInfo);
    if (!pGrid)
        return 2;
    D2UnitStrc* pBelt = pGrid->ppItems[8];
    if (!pBelt)
        return 2;
    return ITEMS_GetBeltType(pBelt);
}

// Finds the belt slot that an item goes to: above one of its kind, or else a free one of the first four.
// 0x0000000140240590
int sub_0000000140240590(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int* pSlot, unsigned char bAnyItem)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return 0;
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    if (!ITEMS_IsBeltable(pItem))
        return 0;
    unsigned char nWidth;
    unsigned char nHeight;
    ITEMS_GetDimensions(pItem, &nWidth, &nHeight);
    if (nWidth != 1 || nHeight != 1)
        return 0;
    const int nBeltType = INVENTORY_GetBeltType(pInventory);
    D2_ASSERT(pInventory->pOwner);
    Record tBelt;
    sub_0000000140297AD0(pInventory->pOwner->nItemsTxtVersion, nBeltType, nullptr /* never read; the original value isn't known */, &tBelt);
    D2InventoryGridStrc* pGrid = INVENTORY_GetGrid(pInventory, 1, &g_BeltGridInfo);
    if (!pGrid)
        return 0;
    for (int i = 0; i < 4; ++i)
    {
        D2UnitStrc* pOther = pGrid->ppItems[i];
        if (!pOther || !sub_0000000140228D50(pItem, pOther))
            continue;
        for (int j = i; j < tBelt.nBoxes; j += 4)
        {
            if (!pGrid->ppItems[j])
            {
                *pSlot = j;
                return 1;
            }
        }
    }
    if (!bAnyItem)
    {
        Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->dwClassId);
        if (!pRecord || !pRecord->nAutoBelt)
            return 0;
    }
    for (int i = 0; i < 4; ++i)
    {
        if (!pGrid->ppItems[i])
        {
            *pSlot = i;
            return 1;
        }
    }
    return 0;
}
