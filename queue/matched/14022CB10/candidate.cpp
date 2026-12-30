#include "D2Assert.h"

struct Record_140214DE0
{
    char unk0x000[0x12E];
    short wType;                            // 0x12E
    short wType2;                          // 0x130
    char unk0x132[0x1C0 - 0x132];
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nItemId);   // 0x0000000140214DE0

struct D2DataTablesStrc
{
    char unk0x0000[0x1350];
    int nItemTypesTxtRecordCount;                    // 0x1350
    char unk0x1354[0x1360 - 0x1354];
    int nItemTypesEquivStride;                    // 0x1360
    char unk0x1364[4];
    unsigned int* pItemTypesEquivTable;           // 0x1368
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern const int g_dwBitMasks[32];   // 0x0000000141578EC0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline int DATATBLS_GetItemTypesCount(unsigned char nVersion)
{
    return DATATBLS_GetDataTables(nVersion)->nItemTypesTxtRecordCount;
}

inline int ITEMS_GetItemTypeFromItemId(unsigned char nVersion, unsigned int nItemId)
{
    Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(nVersion, nItemId);
    if (!pItemsTxtRecord)
    {
        D2_ASSERT(false);
        return -1;
    }
    return pItemsTxtRecord->wType;
}

// Tells whether an item's first or second type is the given type or one of its descendants.
// 0x000000014022CB10
int sub_000000014022CB10(unsigned char nVersion, int nItemId, int nItemType)
{
    if (nItemType < 0 || nItemType >= DATATBLS_GetItemTypesCount(nVersion))
        return 0;

    Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(nVersion, nItemId);
    if (!pItemsTxtRecord)
        return 0;

    int nType = ITEMS_GetItemTypeFromItemId(nVersion, nItemId);
    if (nType < 0 || nType >= DATATBLS_GetItemTypesCount(nVersion))
        return 0;

    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    unsigned int* pNest = &pDataTables->pItemTypesEquivTable[nType * pDataTables->nItemTypesEquivStride];
    if (pNest[nItemType >> 5] & g_dwBitMasks[nItemType & 0x1F])
        return 1;

    nType = pItemsTxtRecord->wType2;
    if (nType == 0 || nType >= DATATBLS_GetItemTypesCount(nVersion))
        return 0;

    pNest = &pDataTables->pItemTypesEquivTable[nType * pDataTables->nItemTypesEquivStride];
    return pNest[nItemType >> 5] & g_dwBitMasks[nItemType & 0x1F];
}
