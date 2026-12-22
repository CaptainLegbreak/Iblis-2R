#include "D2Assert.h"
#include <string.h>
// INVENTORY_CanItemBePlaced (D2MOO D2Inventory.cpp): whether an item fits a page of the inventory at a position,
// counting the distinct items it would cover and returning the last of them.
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct Unit
{
    int nType;                              // 0x000
    uint32_t nClass;                        // 0x004
    char pad008[0x1B5];
    uint8_t nVersion;                       // 0x1BD
};
struct Record_14025BCE0
{
    char pad000[0x11E];
    uint8_t nInvWidth;                      // 0x11E
    uint8_t nInvHeight;                     // 0x11F
};
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0

struct Info
{
    unsigned char width, height;
    unsigned short pad02;
    int pad04;
    unsigned long long pad08;
    unsigned long long pad10;
    Info() {}
    Info(const Info& tOther) { memcpy(this, &tOther, sizeof(Info)); }
};
struct InventoryRecord_140286670
{
    char pad00[0x10];
    Info tGrid;                             // 0x10
    char pad28[0xC8];
};
struct D2DataTablesStrc
{
    char pad0000[0x15A8];
    InventoryRecord_140286670* pInventoryTxt;   // 0x15A8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

struct Grid { void* unknown0; void* unknown8; unsigned char width,height; char gap[6];Unit** items;};
struct Inventory { unsigned signature; };
Grid* sub_0000000140285100(Inventory* inventory, unsigned long long index, const Info* info);   // 0x0000000140285100

inline void ITEMS_GetDimensions_140286670(Unit* pItem, uint8_t* pWidth, uint8_t* pHeight)
{
    if (Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nVersion, pItem->nClass))
    {
        *pWidth = pRecord->nInvWidth;
        *pHeight = pRecord->nInvHeight;
    }
}

// 0x0000000140286670
int sub_0000000140286670(Inventory* pInventory, Unit* pItem, int nX, int nY, unsigned int nRecord, Unit** ppHit, int* pHitCount, uint8_t nPage)
{
    *pHitCount = 0;
    if (!pInventory || pInventory->signature != 0x1020304 || !pItem || pItem->nType != 4 || nPage == 0xFF || nX < 0 || nY < 0)
        return 0;
    uint8_t nWidth;
    uint8_t nHeight;
    ITEMS_GetDimensions_140286670(pItem, &nWidth, &nHeight);
    if (!nWidth || !nHeight)
        return 0;
    D2_ASSERT(pItem->nVersion >= 1 && pItem->nVersion <= 3);
    Info tInfo = g_0000000141E14C40[pItem->nVersion].pDataTables->pInventoryTxt[nRecord].tGrid;
    Grid* pGrid = sub_0000000140285100(pInventory, nPage + 2, &tInfo);
    if (!pGrid)
        return 0;
    int bFree = 1;
    for (int y = nY; y < nY + nHeight; ++y)
    {
        if (y >= pGrid->height)
        {
            bFree = 0;
            continue;
        }
        for (int x = nX; x < nX + nWidth; ++x)
        {
            if (x >= pGrid->width)
            {
                bFree = 0;
                break;
            }
            Unit* pHit = pGrid->items[pGrid->width * y + x];
            if (pHit)
            {
                bFree = 0;
                if (*ppHit == pHit)
                    break;
                ++*pHitCount;
                *ppHit = pHit;
            }
        }
    }
    return bFree;
}
