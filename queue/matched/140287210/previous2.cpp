#include "D2Assert.h"
#include <new>

struct StatList;
struct StatRecord;
struct Record_1400F94C0;
struct Unit;

struct ItemLink
{
    char unk0x00[0x28];
    Unit* pNext;                          // 0x28
};

struct ItemData
{
    char unk0x00[0x4E];
    unsigned short aValues[0x29];                   // 0x4E
    ItemLink tLink;                       // 0xA0
};

struct Unit
{
    int type;                                 // 0x00
    unsigned int classId;                         // 0x04
    int dwUnitId;                                   // 0x08
    int dwMode;                                     // 0x0C
    ItemData* pItemData;                  // 0x10
    char unk0x18[0x70];
    StatList* stats;                      // 0x88
    char unk0x90[0x12D];
    unsigned char tableIndex;                     // 0x1BD
};

struct GridInfo
{
    unsigned char width;                            // 0x00
    unsigned char height;                           // 0x01
    int aData[5];                                   // 0x04
};

struct Grid_140287210
{
    Unit* pFirstItem;                     // 0x00
    void* unk0x08;                                  // 0x08
    unsigned char width;                            // 0x10
    unsigned char height;                           // 0x11
    char unk0x12[6];
    Unit** items;                         // 0x18
};

struct GridArray_140287210
{
    Grid_140287210* data;
    size_t size, capacity;
};

struct Inventory_140287210
{
    unsigned int dwSignature;                       // 0x00
    Unit* pOwner;                         // 0x08
    char unk0x10[0x10];
    GridArray_140287210 grids;                      // 0x20
};

struct InventoryRecord
{
    char unk0x00[0x10];
    GridInfo tGrid;                       // 0x10
    char unk0x28[0xF0 - 0x28];
};

struct D2DataTablesStrc
{
    char unk0x00[0x15A8];
    InventoryRecord* pRecords_15A8;// 0x15A8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct ClassMap_14027F560
{
    unsigned int nClass;
    int nValue;
};
extern ClassMap_14027F560 g_0000000141D29480[8]; // 0x0000000141D29480

struct Record_14025BCE0
{
    char unk0x00[0x12E];
    short wType;                                    // 0x12E
};

Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nId);   // 0x000000014025BCE0
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int sub_00000001402726B0(Unit* pItem);   // 0x00000001402726B0

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
void sub_000000014028B320(GridArray_140287210*, size_t);   // 0x000000014028B320
// iblis: differs its definition calls the array type plain Array
struct Allocator_140285100;
struct AllocatorVTable
{
    void* slot0;
    void* (*Allocate)(Allocator_140285100*, size_t, size_t);
};
struct Allocator_140285100
{
    AllocatorVTable* vtable;
};
extern Allocator_140285100 g_0000000141D0B100;   // 0x0000000141D0B100
// iblis: differs the allocator object, as in the unit of 0x0000000140285100

// iblis: differs this unit's own view of the types; same registers and sizes
__forceinline void Init(Grid_140287210* grid, const GridInfo* info)
{
    grid->width = info->width;
    grid->height = info->height;
    sub_00000001407D0100();
    size_t count = (size_t)grid->width * grid->height;
    grid->items = new (g_0000000141D0B100.vtable->Allocate(&g_0000000141D0B100, count * sizeof(Unit*), 8)) Unit*[count]();
}

// The body submitted for 0x0000000140285100, here because the caller was compiled knowing it (LTCG).
// 0x0000000140285100
static __declspec(noinline) Grid_140287210* sub_0000000140285100(Inventory_140287210* inventory, size_t index, const GridInfo* info)
{
    if (inventory->grids.size > index)
    {
        auto* grid = inventory->grids.data + index;
        if (!info)
        {
            if (!grid->items)
                return nullptr;
        }
        else
        {
            auto value = grid->items;
            if (!value)
                Init(grid, info);
            if (grid->width != info->width || grid->height != info->height)
                return nullptr;
        }
        return grid;
    }
    if (!info)
        return nullptr;
    auto* array = &inventory->grids;
    sub_000000014028B320(array, index + 1);
    auto* grid = array->data + array->size - 1;
    Init(array->data + array->size - 1, info);
    return grid;
}

// The verified body of 0x000000014026E080, here because the caller was compiled knowing it (LTCG).
// 0x000000014026E080
static __declspec(noinline) int sub_000000014026E080(Unit* pItem, int nIndex)
{
    if (pItem && pItem->type == 4 && pItem->pItemData)
        return pItem->pItemData->aValues[nIndex];
    return 0;
}

// The same, inlined (LTCG).
__forceinline unsigned short GetItemValue(Unit* pItem, int nIndex)
{
    if (!pItem || pItem->type != 4)
        return 0;
    ItemData* pItemData = pItem->pItemData;
    if (!pItemData)
        return 0;
    return pItemData->aValues[nIndex];
}

// Maps the player form or class through a table; monsters use the common type (0x000000014027F560, inlined by LTCG).
__forceinline int GetInventoryRecordId(Unit* pUnit, unsigned char nForm, int bFlag)
{
    D2_ASSERT(pUnit);
    int nResult = -1;
    switch (pUnit->type)
    {
    case 0:
        switch (nForm)
        {
        case 1: nResult = 6; break;
        case 2: nResult = 7; break;
        case 3: nResult = 9; break;
        case 4:
            switch (bFlag)
            {
            case 0: nResult = 8; break;
            default: nResult = 10; break;
            }
            break;
        default:
            for (unsigned int i = 0; i < 8; ++i)
            {
                if (pUnit->classId == g_0000000141D29480[i].nClass)
                {
                    nResult = g_0000000141D29480[i].nValue;
                    break;
                }
            }
        }
        break;
    case 1: nResult = 5; break;
    }
    return nResult;
}

inline Unit* GetNextItem(Unit* pItem)
{
    if (pItem->type != 4 || !pItem->pItemData)
        return nullptr;
    ItemLink* pLink = &pItem->pItemData->tLink;
    if (!pLink)
        return nullptr;
    return pLink->pNext;
}

inline int GetQuantity(Unit* pItem)
{
    StatList* pStatList = pItem->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = (StatRecord*)sub_00000001400F94C0(pItem->tableIndex, 70);
    if (!pRecord)
        return 0;
    return GetTotal(pStatList, 70 << 16, pRecord);
}

inline bool IsPlayer(Unit* pUnit)
{
    if (!pUnit)
        return false;
    return pUnit->type == 0;
}

// Finds a stack in the inventory's third grid that holds the same kind of item as pItem and isn't full yet.
// 0x0000000140287210
Unit* sub_0000000140287210(Inventory_140287210* pInventory, Unit* pItem)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return nullptr;
    GridInfo tInfo;
    GridInfo* pInfo = nullptr;
    Unit* pOwner = pInventory->pOwner;
    if (IsPlayer(pOwner))
    {
        const int nRecord = GetInventoryRecordId(pOwner, 0, 1);
        D2_ASSERT(pOwner->tableIndex >= 1 && pOwner->tableIndex <= 3);
        tInfo = g_aDataTables[pOwner->tableIndex].pDataTables->pRecords_15A8[(unsigned int)nRecord].tGrid;
        pInfo = &tInfo;
    }
    Grid_140287210* pGrid = sub_0000000140285100(pInventory, 2, pInfo);
    if (!pGrid)
        return nullptr;
    for (Unit* pOther = pGrid->pFirstItem; pOther && pOther->type == 4; pOther = GetNextItem(pOther))
    {
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pOther->tableIndex, pOther->classId);
        if (pRecord && pRecord->wType == 18 && GetItemValue(pOther, 0) == (unsigned short)sub_000000014026E080(pItem, 0)
            && GetQuantity(pOther) < sub_00000001402726B0(pOther))
            return pOther;
    }
    return nullptr;
}
