#include "D2Assert.h"
#include <new>

struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310

struct Unit;
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the parameters the caller really passes, and types of this unit

inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

struct Unit
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    char unk0x08[0x1B5];
    unsigned char nDataSet;                 // 0x1BD
};

struct Settings_077F30
{
    char unk0x00[0x5C];
    unsigned char n5C;                      // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

struct GridInfo_1401DCFF0
{
    unsigned char nWidth;                   // 0x00
    unsigned char nHeight;                  // 0x01
    int nData04;                            // 0x04
    int nData08;                            // 0x08
    int nData0C;                            // 0x0C
    int nData10;                            // 0x10
    int nData14;                            // 0x14

    GridInfo_1401DCFF0() {}
};

struct D2InventoryRecord
{
    char unk0x00[0x10];
    GridInfo_1401DCFF0 tGrid;                         // 0x10
    char unk0x28[0xC8];
};

struct D2DataTablesStrc_1401DCFF0
{
    char unk0x00[0x1588];
    D2InventoryRecord* pInventoryRecords;   // 0x1588
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc_1401DCFF0* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Grid_1401DCFF0
{
    char unk0x00[0x10];
    unsigned char nWidth;                   // 0x10
    unsigned char nHeight;                  // 0x11
    char unk0x12[6];
    Unit** ppItems;                         // 0x18
};

struct GridArray
{
    Grid_1401DCFF0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Inventory_1401DCFF0
{
    unsigned int dwSignature;               // 0x00
    Unit* pOwner;                           // 0x08
    char unk0x10[0x10];
    GridArray tGrids;                       // 0x20
};

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
void sub_00000001402442F0(GridArray* pArray, size_t nSize);   // 0x00000001402442F0
// iblis: differs the parameters the caller really passes, and types of this unit
struct IAllocator_415AEB00;
struct AllocatorVTable
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00*, size_t, size_t);
};
struct IAllocator_415AEB00
{
    AllocatorVTable* pVTable;
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

__forceinline void GRID_Init(Grid_1401DCFF0* pGrid, const GridInfo_1401DCFF0* pInfo)
{
    pGrid->nWidth = pInfo->nWidth;
    pGrid->nHeight = pInfo->nHeight;
    sub_000000014075F1C0();
    size_t nCount = (size_t)pGrid->nWidth * pGrid->nHeight;
    pGrid->ppItems = new (allocator.pVTable->Allocate(&allocator, nCount * sizeof(Unit*), 8)) Unit*[nCount]();
}

// The callee, whose body the link knew here: it keeps no pointer to the grid info.
// 0x000000014023E110
static __declspec(noinline) Grid_1401DCFF0* INVENTORY_GetGrid(Inventory_1401DCFF0* pInventory, size_t nIndex, const GridInfo_1401DCFF0* pInfo)
{
    if (pInventory->tGrids.nSize > nIndex)
    {
        Grid_1401DCFF0* pGrid = pInventory->tGrids.pData + nIndex;
        if (!pInfo)
        {
            if (!pGrid->ppItems)
                return nullptr;
        }
        else
        {
            Unit** ppItems = pGrid->ppItems;
            if (!ppItems)
                GRID_Init(pGrid, pInfo);
            if (pGrid->nWidth != pInfo->nWidth || pGrid->nHeight != pInfo->nHeight)
                return nullptr;
        }
        return pGrid;
    }
    if (!pInfo)
        return nullptr;
    GridArray* pArray = &pInventory->tGrids;
    sub_00000001402442F0(pArray, nIndex + 1);
    Grid_1401DCFF0* pGrid = pArray->pData + pArray->nSize - 1;
    GRID_Init(pArray->pData + pArray->nSize - 1, pInfo);
    return pGrid;
}

int sub_00000001402385C0(Unit* pUnit, unsigned char nForm, int bFlag);   // 0x00000001402385C0
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970

struct InventoryGridWidget
{
    char unk0x00[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
    char unk0x5CC[0x64];
    unsigned char nPage;                    // 0x630
};

struct GridPosition
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

inline Unit* GetActiveUnit(const InventoryGridWidget* pWidget)
{
    if (pWidget->nUnitId != -1 || pWidget->nUnitType != 6)
        return CLIENT_FindUnit(pWidget->nUnitId, pWidget->nUnitType);
    return nullptr;
}

inline bool IsSettingOne()
{
    if (g_0000000141D22448)
        return g_0000000141D22448->n5C == 1;
    return false;
}

inline unsigned char UNITS_GetVersion(const Unit* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nDataSet;
}

inline D2DataTablesStrc_1401DCFF0* DATATBLS_Get(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline void DATATBLS_GetInventoryGridInfo(unsigned char nVersion, unsigned int nRecord, GridInfo_1401DCFF0* pInfo)
{
    const D2InventoryRecord* pRecord = &DATATBLS_Get(nVersion)->pInventoryRecords[nRecord];
    *pInfo = pRecord->tGrid;
}

inline Unit* INVENTORY_GetItemFromPage(Inventory_1401DCFF0* pInventory, int nX, int nY, unsigned int nRecord, unsigned char nPage)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    GridInfo_1401DCFF0 tInfo;
    DATATBLS_GetInventoryGridInfo(UNITS_GetVersion(pInventory->pOwner), nRecord, &tInfo);
    Grid_1401DCFF0* pGrid = INVENTORY_GetGrid(pInventory, nPage + 2, &tInfo);
    if (!pGrid)
        return nullptr;
    if (nX < 0 || nX > pGrid->nWidth || nY < 0 || nY > pGrid->nHeight)
        return nullptr;
    return pGrid->ppItems[nY * pGrid->nWidth + nX];
}

// 0x00000001401DCFF0
Unit* sub_00000001401DCFF0(InventoryGridWidget* pWidget, GridPosition* pPosition)
{
    Unit* pItem = nullptr;
    Unit* pUnit = GetActiveUnit(pWidget);
    if (pUnit)
    {
        unsigned int nRecord = sub_00000001402385C0(pUnit, pWidget->nPage, !IsSettingOne() ? 1 : 0);
        unsigned char nPage = pWidget->nPage;
        int nY = pPosition->nY;
        int nX = pPosition->nX;
        Inventory_1401DCFF0* pInventory = static_cast<Inventory_1401DCFF0*>(sub_0000000140236970(pUnit));
        pItem = INVENTORY_GetItemFromPage(pInventory, nX, nY, nRecord, nPage);
    }
    return pItem;
}
