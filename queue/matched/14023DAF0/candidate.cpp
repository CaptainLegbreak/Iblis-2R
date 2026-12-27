// iblis: std:c++17
#include <cstdint>

void* memset(void*, int, size_t);   // 0x00000001414E2C00

struct Record_140214DE0
{
    char unk0x000[0x11E];
    unsigned char nWidth;                // 0x11E
    unsigned char nHeight;               // 0x11F
};
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0

struct D2UnitStrc;
struct D2ItemExtraStrc
{
    void* pParentInv;                       // 0x00
    char unk0x08[0x10];
    unsigned char nNodePos;                 // 0x18
    D2UnitStrc* pPrevGridItem;              // 0x20
    D2UnitStrc* pNextGridItem;              // 0x28
};
struct D2ItemDataStrc
{
    char unk0x00[0xA0];
    D2ItemExtraStrc tExtra;                 // 0xA0
};
struct D2DynamicPathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pPath;           // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x040[0x1BD - 0x40];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2InventoryGridStrc
{
    D2UnitStrc* pFirst;                     // 0x00
    D2UnitStrc* pLastItem;                      // 0x08
    unsigned char nGridWidth;                   // 0x10
    unsigned char nGridHeight;              // 0x11
    D2UnitStrc** ppItems;                   // 0x18
};

inline D2ItemExtraStrc* INVENTORY_GetItemExtra(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4 || !pItem->pItemData) return nullptr;
    return &pItem->pItemData->tExtra;
}
inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nXPos;
        return 0;
    }
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nYPos;
        return 0;
    }
}
inline void ITEMS_GetDimensions(D2UnitStrc* pItem, unsigned char* pWidth, unsigned char* pHeight)
{
    if (pItem->dwUnitType == 4)
    {
        Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->dwClassId);
        if (pRecord)
        {
            *pWidth = pRecord->nWidth;
            *pHeight = pRecord->nHeight;
        }
    }
}

// Takes an item out of a grid of an inventory: out of the grid's list, and out of the cells that it covers (all of them, or
// only the first for a grid that holds one item to a cell).
// 0x000000014023DAF0
void sub_000000014023DAF0(D2UnitStrc* pItem, D2InventoryGridStrc* pGrid, int bAllCells)
{
    D2ItemExtraStrc* pExtra = INVENTORY_GetItemExtra(pItem);
    if (!pExtra)
        return;
    if (!pExtra->pPrevGridItem)
    {
        if (pGrid->pFirst == pItem)
            pGrid->pFirst = pExtra->pNextGridItem;
    }
    else if (D2ItemExtraStrc* pPrevious = INVENTORY_GetItemExtra(pExtra->pPrevGridItem))
        pPrevious->pNextGridItem = pExtra->pNextGridItem;
    if (!pExtra->pNextGridItem)
    {
        if (pGrid->pLastItem == pItem)
            pGrid->pLastItem = pExtra->pPrevGridItem;
    }
    else if (D2ItemExtraStrc* pNext = INVENTORY_GetItemExtra(pExtra->pNextGridItem))
        pNext->pPrevGridItem = pExtra->pPrevGridItem;
    if (pGrid->ppItems)
    {
        if (bAllCells)
        {
            const int nX = UNITS_GetXPosition(pItem);
            const int nY = UNITS_GetYPosition(pItem);
            unsigned char nWidth;
            unsigned char nHeight;
            ITEMS_GetDimensions(pItem, &nWidth, &nHeight);
            for (int y = nY; y < nY + nHeight; ++y)
            {
                D2UnitStrc** ppRow = &pGrid->ppItems[pGrid->nGridWidth * y];
                for (int x = nX; x < nX + nWidth; ++x)
                    ppRow[x] = nullptr;
            }
        }
        else
        {
            const int nX = UNITS_GetXPosition(pItem);
            const int nY = UNITS_GetYPosition(pItem);
            D2UnitStrc** ppRow = &pGrid->ppItems[pGrid->nGridWidth * nY]; ppRow[nX] = nullptr;
        }
    }
    pExtra->pNextGridItem = nullptr;
    pExtra->pPrevGridItem = nullptr;
    pExtra->nNodePos = 0;
}
