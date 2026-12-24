#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_140214DE0
{
    char data[0x1C0];
};

struct ItemsTxt_14022CD00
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

struct Item_14022CD00
{
    int dwType;                             // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x1B5];
    uint8_t nDataVersion;                   // 0x1BD
};

extern D2DataTablesSlotStrc g_0000000141D259C0[];   // 0x0000000141D259C0
extern int g_0000000141578EC0[32];   // 0x0000000141578EC0

Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0

// Returns whether the item's first or second item type is, or counts as, the given item type.
// 0x000000014022CD00
unsigned int sub_000000014022CD00(Item_14022CD00* pItem, int nItemType)
{
    if (!pItem || nItemType < 0)
        return 0;

    D2_ASSERT(pItem->nDataVersion >= 1 && pItem->nDataVersion <= 3);
    if (nItemType >= g_0000000141D259C0[pItem->nDataVersion].pDataTables->nItemTypesTxtRecordCount)
        return 0;

    ItemsTxt_14022CD00* pRecord = (ItemsTxt_14022CD00*)sub_0000000140214DE0(pItem->nDataVersion, pItem->dwClassId);
    if (!pRecord)
        return 0;
    int nType = pRecord->wType[0];
    if (nType == -1)
        return 0;

    int nWord = nItemType >> 5;
    int nBit = nItemType & 31;
    D2_ASSERT(pItem->nDataVersion >= 1 && pItem->nDataVersion <= 3);
    D2DataTablesStrc* pTables = g_0000000141D259C0[pItem->nDataVersion].pDataTables;
    unsigned int* pRow = &pTables->pItemTypesEquivTable[nType * pTables->nItemTypesEquivStride];
    if (pRow[nWord] & g_0000000141578EC0[nBit])
        return 1;

    pRecord = (ItemsTxt_14022CD00*)sub_0000000140214DE0(pItem->nDataVersion, pItem->dwClassId);
    if (!pRecord || pRecord->wType[1] <= 0)
        return 0;

    D2_ASSERT(pItem->nDataVersion >= 1 && pItem->nDataVersion <= 3);
    if (pRecord->wType[1] >= g_0000000141D259C0[pItem->nDataVersion].pDataTables->nItemTypesTxtRecordCount)
        return 0;

    pRow = &pTables->pItemTypesEquivTable[pRecord->wType[1] * pTables->nItemTypesEquivStride];
    return pRow[nWord] & g_0000000141578EC0[nBit];
}
