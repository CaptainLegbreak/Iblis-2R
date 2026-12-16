#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_14025BCE0
{
    char data[0x1C0];
};

struct ItemsTxt_140273980
{
    char unk0x000[0x12E];
    short wType[2];                         // 0x12E
};

struct D2DataTablesStrc
{
    char pad0[0x1370];
    int nItemTypesTxtRecordCount;           // 0x1370
    char pad1[0xC];
    int nItemTypesEquivStride;              // 0x1380
    char pad2[0x4];
    unsigned int* pItemTypesEquivTable;     // 0x1388
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

struct Item_140273980
{
    int dwType;                             // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x1B5];
    uint8_t nDataVersion;                   // 0x1BD
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40
extern int g_000000014165ABB0[32];   // 0x000000014165ABB0

Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0

// Returns whether the item's first or second item type is, or counts as, the given item type.
// 0x0000000140273980
unsigned int sub_0000000140273980(Item_140273980* pItem, int nItemType)
{
    if (!pItem || nItemType < 0)
        return 0;

    D2_ASSERT(pItem->nDataVersion >= 1 && pItem->nDataVersion <= 3);
    if (nItemType >= g_0000000141E14C40[pItem->nDataVersion].pDataTables->nItemTypesTxtRecordCount)
        return 0;

    ItemsTxt_140273980* pRecord = (ItemsTxt_140273980*)sub_000000014025BCE0(pItem->nDataVersion, pItem->dwClassId);
    if (!pRecord)
        return 0;
    int nType = pRecord->wType[0];
    if (nType == -1)
        return 0;

    int nWord = nItemType >> 5;
    int nBit = nItemType & 31;
    D2_ASSERT(pItem->nDataVersion >= 1 && pItem->nDataVersion <= 3);
    D2DataTablesStrc* pTables = g_0000000141E14C40[pItem->nDataVersion].pDataTables;
    unsigned int* pRow = &pTables->pItemTypesEquivTable[nType * pTables->nItemTypesEquivStride];
    if (pRow[nWord] & g_000000014165ABB0[nBit])
        return 1;

    pRecord = (ItemsTxt_140273980*)sub_000000014025BCE0(pItem->nDataVersion, pItem->dwClassId);
    if (!pRecord || pRecord->wType[1] <= 0)
        return 0;

    D2_ASSERT(pItem->nDataVersion >= 1 && pItem->nDataVersion <= 3);
    if (pRecord->wType[1] >= g_0000000141E14C40[pItem->nDataVersion].pDataTables->nItemTypesTxtRecordCount)
        return 0;

    pRow = &pTables->pItemTypesEquivTable[pRecord->wType[1] * pTables->nItemTypesEquivStride];
    return pRow[nWord] & g_000000014165ABB0[nBit];
}
