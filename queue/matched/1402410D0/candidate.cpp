#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x1BD - 0x08];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_140214DE0
{
    char unk0x000[0x11E];
    unsigned char nWidth;                // 0x11E
    unsigned char nHeight;               // 0x11F
    char unk0x120[0x12E - 0x120];
    short wItemType;                        // 0x12E
    char unk0x130[0x140 - 0x130];
    unsigned char nBelt;                    // 0x140
};
struct ItemTypeRecord
{
    char unk0x00[0x17];
    unsigned char field_17;                // 0x17
};
struct Record
{
    int n0;                                 // 0x000
    unsigned char nBoxes;                   // 0x004
    void* aRest[32];                        // 0x008
    int aCodes[4];                          // 0x108 what goes there otherwise
    unsigned short aTypes[4];               // 0x118
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1558];
    Record* pRecords1578;                   // 0x1558
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Grid
{
    char unknown0[0x10];
    unsigned char width;                    // 0x10
    unsigned char height;                   // 0x11
    D2UnitStrc** slots;                     // 0x18
};
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x00000001418A6950
extern GridInfo g_BeltGridInfo;   // 0x00000001418A6938
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
};
// Belt places that are spoken for.
struct Places_1402410D0
{
    const short* pData;                     // 0x00
    unsigned long long nSize;               // 0x08

    const short* begin() const { return pData; }
    const short* end() const { return pData + nSize; }
};
struct Vec_140297BA0;

Record_140214DE0* DATATBLS_GetItemsTxtRecord(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
ItemTypeRecord* sub_0000000140226B90(unsigned char nVersion, int nId);   // 0x0000000140226B90
Grid* INVENTORY_GetGrid(D2InventoryStrc* pInventory, unsigned long long nIndex, const GridInfo* pInfo);   // 0x000000014023E110
// iblis: differs the same objects under the types this unit uses
void sub_0000000140297AD0(unsigned char nVersion, int nBelt, void* pUnused, Record* pOut);   // 0x0000000140297AD0
void sub_0000000140297BA0(unsigned char nVersion, int nIndex, Vec_140297BA0* pOut);   // 0x0000000140297BA0
int sub_0000000140228D50(D2UnitStrc* pItem, D2UnitStrc* pOther);   // 0x0000000140228D50
// iblis: differs the same objects under the types this unit uses
int sub_0000000140227820(D2UnitStrc* pItem);   // 0x0000000140227820
int ITEMS_GetBaseCode(D2UnitStrc* pItem);   // 0x00000001402275A0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}
inline bool ITEMS_IsBeltable(D2UnitStrc* pItem)
{
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
        return false;
    Record_140214DE0* pItemsTxt = DATATBLS_GetItemsTxtRecord(pItem->nItemsTxtVersion, pItem->dwClassId);
    D2_ASSERT(pItemsTxt);
    ItemTypeRecord* pItemTypesTxt = sub_0000000140226B90(pItem->nItemsTxtVersion, pItemsTxt->wItemType);
    if (!pItemTypesTxt)
        return false;
    return pItemTypesTxt->field_17 != 0;
}
inline void ITEMS_GetDimensions(D2UnitStrc* pItem, unsigned char* pWidth, unsigned char* pHeight)
{
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
        return;
    Record_140214DE0* pItemsTxt = DATATBLS_GetItemsTxtRecord(pItem->nItemsTxtVersion, pItem->dwClassId);
    if (!pItemsTxt)
        return;
    *pWidth = pItemsTxt->nWidth;
    *pHeight = pItemsTxt->nHeight;
}
inline unsigned char ITEMS_GetBeltType(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem->dwUnitType == 4);
    Record_140214DE0* pItemsTxt = DATATBLS_GetItemsTxtRecord(pItem->nItemsTxtVersion, pItem->dwClassId);
    D2_ASSERT(pItemsTxt);
    return pItemsTxt->nBelt;
}
inline int INVENTORY_GetBeltType(D2InventoryStrc* pInventory)
{
    if (pInventory->dwSignature != 0x1020304)
        return 2;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, &g_GridInfo);
    if (!pGrid)
        return 2;
    D2UnitStrc* pBelt = pGrid->slots[8];
    if (!pBelt)
        return 2;
    return ITEMS_GetBeltType(pBelt);
}
inline void DATATBLS_GetBeltTypes(unsigned char nVersion, int nBelt, unsigned short* pTypes)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    for (int i = 0; i < 4; ++i)
        pTypes[i] = pDataTables->pRecords1578[nBelt].aTypes[i];
}
inline int ITEMS_FitsColumn(D2UnitStrc* pItem, short nType, int dwCode)
{
    if (!pItem)
        return 0;
    const int nItemType = sub_0000000140227820(pItem);
    const int dwItemCode = ITEMS_GetBaseCode(pItem);
    if (dwCode == '    ')
        return nItemType == nType ? 1 : 0;
    return dwItemCode == dwCode ? 1 : 0;
}
template <class Iter, class T>
inline Iter Find(Iter pFirst, Iter pLast, const T& tValue)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (*pFirst == tValue)
            break;
    }
    return pFirst;
}

// Finds a free place in the belt for an item: in a column that holds its kind or is meant for it, and not one of those spoken for.
// 0x00000001402410D0
int sub_00000001402410D0(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int* pFreeSlot, const Places_1402410D0* pTaken)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return 0;
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
        return 0;
    if (!ITEMS_IsBeltable(pItem))
        return 0;
    unsigned char nWidth;
    unsigned char nHeight;
    ITEMS_GetDimensions(pItem, &nWidth, &nHeight);
    if (nWidth != 1 || nHeight != 1)
        return 0;
    const int nBelt = INVENTORY_GetBeltType(pInventory);
    Record tBelt;
    sub_0000000140297AD0(UNITS_GetVersion(pItem), nBelt, nullptr /* never read; the original value isn't known */, &tBelt);
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 1, &g_BeltGridInfo);
    if (!pGrid)
        return 0;
    unsigned short aTypes[4];
    int aCodes[4];
    DATATBLS_GetBeltTypes(UNITS_GetVersion(pItem), nBelt, aTypes);
    sub_0000000140297BA0(UNITS_GetVersion(pItem), nBelt, (Vec_140297BA0*)aCodes);
    const unsigned char nBoxes = tBelt.nBoxes;
    for (int nColumn = 0; nColumn < 4; ++nColumn)
    {
        D2UnitStrc* pFirst = pGrid->slots[nColumn];
        const int bFits = pFirst ? sub_0000000140228D50(pItem, pFirst) : ITEMS_FitsColumn(pItem, aTypes[nColumn], aCodes[nColumn]);
        if (!bFits)
            continue;
        for (short nSlot = (short)nColumn; nSlot < nBoxes; nSlot += 4)
        {
            if (!pGrid->slots[nSlot] && Find(pTaken->begin(), pTaken->end(), nSlot) == pTaken->end())
            {
                *pFreeSlot = nSlot;
                return 1;
            }
        }
    }
    return 0;
}
