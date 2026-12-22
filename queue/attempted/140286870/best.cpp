#include <emmintrin.h>
#include "D2Assert.h"

struct Unit
{
    int type;                                       // 0x00
    unsigned int classId;                           // 0x04
    char unk0x08[0x1BD - 0x08];
    unsigned char tableIndex;                       // 0x1BD
};

struct Record_14025BCE0
{
    char unk0x000[0x80];
    int dwCode;                                     // 0x80
    char unk0x084[0x11E - 0x84];
    unsigned char nWidth;                           // 0x11E
    unsigned char nHeight;                          // 0x11F
};
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nClassId);   // 0x000000014025BCE0

// The grid's size and layout as InventoryTxt gives them (width and height are the first two bytes).
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
struct GridInfo
{
    unsigned char width;                            // 0x00
    unsigned char height;                           // 0x01
    int n04, n08, n0C, n10, n14;                    // 0x04

    GridInfo(const GridInfo& tOther)
    {
        // non-original: the 24 bytes are read before they are written, as the original's copy does
        __m128 tLow = _mm_loadu_ps(reinterpret_cast<const float*>(&tOther));
        __m128d tHigh = _mm_load_sd(reinterpret_cast<const double*>(&tOther) + 2);
        _mm_storeu_ps(reinterpret_cast<float*>(this), tLow);
        _mm_store_sd(reinterpret_cast<double*>(this) + 2, tHigh);
    }
};

struct Grid_140286870
{
    Unit* pFirstItem;                               // 0x00
    void* unk0x08;                                  // 0x08
    unsigned char width;                            // 0x10
    unsigned char height;                           // 0x11
    char unk0x12[6];
    Unit** items;                                   // 0x18
};

struct Inventory_140286870
{
    unsigned int dwSignature;                       // 0x00
};

struct InventoryRecord
{
    char unk0x00[0x10];
    GridInfo tGrid;                                 // 0x10
    char unk0x28[0xF0 - 0x28];
};
struct D2DataTablesStrc
{
    char unk0x00[0x15A8];
    InventoryRecord* pRecords_15A8;                 // 0x15A8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;                  // 0x00
    void* pUnused;                                  // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

Grid_140286870* sub_0000000140285100(Inventory_140286870* pInventory, unsigned long long nGrid, const GridInfo* pInfo);   // 0x0000000140285100
// iblis: differs this unit's own view of the types; same registers and sizes

inline void ITEMS_GetDimensions(Unit* pItem, unsigned char* pWidth, unsigned char* pHeight)
{
    if (Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->classId))
    {
        *pWidth = pRecord->nWidth;
        *pHeight = pRecord->nHeight;
    }
}

// Whether pItem fits at (nX, nY) in grid nGrid of the inventory: inside the grid, over at most one other item (left in
// *ppOther), and, when bNoCube, not over a Horadric Cube.
// 0x0000000140286870
int sub_0000000140286870(Inventory_140286870* pInventory, Unit* pItem, int nX, int nY, unsigned int nRecord, Unit** ppOther, unsigned char nGrid, int bNoCube)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304 || !pItem || pItem->type != 4 || nGrid == 0xFF || nX < 0 || nY < 0)
        return 0;

    unsigned char nWidth, nHeight;
    ITEMS_GetDimensions(pItem, &nWidth, &nHeight);
    if (!nWidth || !nHeight)
        return 0;

    D2_ASSERT(pItem->tableIndex >= 1 && pItem->tableIndex <= 3);
    GridInfo tInfo = g_aDataTables[pItem->tableIndex].pDataTables->pRecords_15A8[nRecord].tGrid;
    Grid_140286870* pGrid = sub_0000000140285100(pInventory, nGrid + 2, &tInfo);
    if (!pGrid)
        return 0;

    int nEndY = nY + nHeight;
    int nEndX;
    if (nEndY > pGrid->height || (nEndX = nX + nWidth) > pGrid->width)
        return 0;

    Unit* pLast = nullptr;
    int nCount = 0;
    for (int y = nY; y < nEndY; ++y)
    {
        for (int x = nX; x < nEndX; ++x)
        {
            Unit* pOther = pGrid->items[x + pGrid->width * y];
            if (pOther)
            {
                const unsigned int nClassId = pOther->classId;
                const unsigned char nVersion = pItem->tableIndex;
                *ppOther = pOther;
                Record_14025BCE0* pRecord = sub_000000014025BCE0(nVersion, nClassId);
                if (bNoCube && pRecord->dwCode == 0x20786F62)
                    return 0;
                if (pOther != pLast)
                {
                    pLast = pOther;
                    ++nCount;
                }
            }
        }
    }
    if (nCount > 1)
    {
        *ppOther = nullptr;
        return 0;
    }
    return 1;
}
