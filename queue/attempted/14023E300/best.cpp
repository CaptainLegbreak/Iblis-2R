#include "D2Assert.h"
#include <new>

struct D2UnitStrc;
struct D2InventoryStrc;
struct D2ItemExtraStrc
{
    struct D2InventoryStrc* pParentInv;     // 0x00
    char unk0x08[0x18 - 0x08];
    unsigned char nNodePos;                 // 0x18
    unsigned char nNodePosOther;            // 0x19
    D2UnitStrc* pPrevGridItem;              // 0x20
    D2UnitStrc* pNextGridItem;              // 0x28
};
struct D2ItemDataStrc
{
    char unk0x00[0x55];
    unsigned char nInvPage;                 // 0x55
    char unk0x56[0xA0 - 0x56];
    D2ItemExtraStrc tExtra;                 // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int nMode;                              // 0x00C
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
    char unk0x38[0x4C - 0x38];
    int nItems;                             // 0x4C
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
extern const D2InventoryGridInfoStrc g_GridInfo;   // 0x00000001418A6950
extern const D2InventoryGridInfoStrc g_BeltGridInfo;   // 0x00000001418A6938
D2InventoryGridStrc* INVENTORY_GetGrid(D2InventoryStrc* inventory, size_t index, const D2InventoryGridInfoStrc* info);   // 0x000000014023E110
int sub_000000014023DA60(D2InventoryGridStrc* pGrid, int nX, int nY, unsigned char nWidth, unsigned char nHeight);   // 0x000000014023DA60
int INVENTORY_RemoveItem(D2UnitStrc* pItem);   // 0x000000014023DD50
void sub_000000014023E290(D2InventoryStrc* inventory, D2UnitStrc* item);   // 0x000000014023E290
void sub_0000000140237520(D2UnitStrc* pUnit, int nX);   // 0x0000000140237520
void sub_0000000140237590(D2UnitStrc* pUnit, int nY);   // 0x0000000140237590
void sub_000000014022CFE0(D2UnitStrc* item, int nValue);   // 0x000000014022CFE0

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
__forceinline void INVENTORY_AddToGridList(D2InventoryStrc* pInventory, D2InventoryGridStrc* pGrid, D2UnitStrc* pItem)
{
    D2ItemExtraStrc* pInvData = ITEMS_GetInvData(pItem);
    if (!pInvData || pInvData->pParentInv != pInventory)
        return;
    if (pGrid->pLastItem)
    {
        D2ItemExtraStrc* pInvLast = ITEMS_GetInvData(pGrid->pLastItem);
        if (pInvLast)
            pInvLast->pNextGridItem = pItem;
    }
    else
        pGrid->pFirst = pItem;
    pInvData->pPrevGridItem = pGrid->pLastItem;
    pGrid->pLastItem = pItem;
}
__forceinline void INVENTORY_FillGrid(D2InventoryGridStrc* pGrid, int nX, int nY, unsigned char nWidth, unsigned char nHeight, D2UnitStrc* pItem)
{
    for (int y = nY; y < nY + nHeight; ++y)
    {
        D2UnitStrc** ppCells = &pGrid->ppItems[y * pGrid->nGridWidth];
        for (int x = nX; x < nX + nWidth; ++x)
            ppCells[x] = pItem;
    }
}
__forceinline void ITEMS_SetInvPage(D2UnitStrc* pItem, unsigned char nPage)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->nInvPage = nPage;
}

// Puts an item in a grid of an inventory if there's room: on the body, in the belt or on a page.
// 0x000000014023E300
int sub_000000014023E300(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nX, int nY, int nGrid, unsigned int nInvRecord, int nUnused)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return 0;
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    D2ItemExtraStrc* pInvData = ITEMS_GetInvData(pItem);
    if (!pInvData)
        return 0;
    unsigned char nHeight;
    unsigned char nWidth;
    ITEMS_GetDimensions(pItem, &nWidth, &nHeight);
    if (nWidth <= 0 || nHeight <= 0)
        return 0;
    D2InventoryGridStrc* pGrid = nullptr;
    if (nGrid >= 2)
    {
        D2InventoryGridInfoStrc tInfo;
        DATATBLS_GetInventoryGridInfo(pItem->nItemsTxtVersion, nInvRecord, &tInfo);
        if (nX < 0 || nX + nWidth > tInfo.nGridWidth || nY < 0 || nY + nHeight > tInfo.nGridHeight)
            return 0;
        pGrid = INVENTORY_GetGrid(pInventory, nGrid, &tInfo);
    }
    else
    {
        nWidth = 1;
        nHeight = 1;
        switch (nGrid)
        {
        case 0:
            pGrid = INVENTORY_GetGrid(pInventory, nGrid, &g_GridInfo);
            break;
        case 1:
            pGrid = INVENTORY_GetGrid(pInventory, nGrid, &g_BeltGridInfo);
            break;
        }
    }
    if (!pGrid)
        return 0;
    if (!sub_000000014023DA60(pGrid, nX, nY, nWidth, nHeight))
        return 0;
    INVENTORY_RemoveItem(pItem);
    sub_000000014023E290(pInventory, pItem);
    INVENTORY_AddToGridList(pInventory, pGrid, pItem);
    INVENTORY_FillGrid(pGrid, nX, nY, nWidth, nHeight, pItem);
    pInvData->nNodePos = nGrid + 1;
    ++pInventory->nItems;
    sub_0000000140237520(pItem, nX);
    sub_0000000140237590(pItem, nY);
    if (pInventory->pOwner && pInventory->pOwner->dwUnitType == 0)
        sub_000000014022CFE0(pItem, pInventory->pOwner->dwUnitId);
    else
        sub_000000014022CFE0(pItem, -1);
    if (nGrid >= 2)
        ITEMS_SetInvPage(pItem, nGrid - 2);
    switch (nGrid)
    {
    case 0:
        if (nX < 11)
            pInvData->nNodePosOther = 3;
        else
            pInvData->nNodePosOther = 4;
        break;
    case 1:
        pInvData->nNodePosOther = 2;
        break;
    default:
        pInvData->nNodePosOther = 1;
        break;
    }
    return 1;
}
