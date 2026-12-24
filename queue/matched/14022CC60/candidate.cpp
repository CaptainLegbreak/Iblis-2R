#include "D2Assert.h"

struct D2DataTablesStrc
{
    char pad0[0x1350];
    int nItemTypesTxtRecordCount;
    char pad1[0xC];
    int nItemTypesEquivStride;
    char pad2[0x4];
    unsigned int* pItemTypesEquivTable;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pReserved;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern int g_dwBitMasks[32];                    // 0x0000000141578EC0

// 0x000000014022CC60
unsigned int sub_000000014022CC60(unsigned char nDataFlag, int nItemType1, int nItemType2)
{
    if (nItemType1 < 0)
    {
        return 0;
    }

    D2_ASSERT(nDataFlag >= 1 && nDataFlag <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nDataFlag].pDataTables;
    if (nItemType1 >= pDataTables->nItemTypesTxtRecordCount || nItemType2 < 0 || nItemType2 >= pDataTables->nItemTypesTxtRecordCount)
    {
        return 0;
    }

    unsigned int* pRow = &pDataTables->pItemTypesEquivTable[nItemType1 * pDataTables->nItemTypesEquivStride];
    return pRow[nItemType2 >> 5] & g_dwBitMasks[nItemType2 & 31];
}
