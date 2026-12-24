#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_14026DE80
{
    short nKey;                             // 0x00
    char pad2[0x8 - 0x2];
    int nId;                                // 0x08
    char padC[0x150 - 0xC];
};

struct RecordArray_14026DE80
{
    Record_14026DE80* pData;                // 0x00
    unsigned long long nCount;              // 0x08

    Record_14026DE80* begin() { return pData; }
    Record_14026DE80* end() { return pData + nCount; }
};

struct D2DataTablesStrc
{
    char unk0x00[0x520];
    RecordArray_14026DE80 tRecords;         // 0x558
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

// 0x000000014026DE80
Record_14026DE80* sub_000000014026DE80(uint8_t nVersion, int bHigh, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    Record_14026DE80* pResult = nullptr;
    short nKey = bHigh ? 100 : 0;
    for (Record_14026DE80& tRecord : pTables->tRecords)
    {
        if (tRecord.nId == nId && tRecord.nKey == nKey)
        {
            pResult = &tRecord;
            break;
        }
    }
    return pResult;
}
