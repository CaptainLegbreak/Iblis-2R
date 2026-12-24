#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_14026DF10
{
    short nKey;                             // 0x00
    char pad2[0x10 - 0x2];
    int nLevel;                             // 0x10
    int nId;                                // 0x14
    char pad18[0x150 - 0x18];
};

struct RecordArray_14026DF10
{
    Record_14026DF10* pData;                // 0x00
    unsigned long long nCount;              // 0x08

    Record_14026DF10* begin() { return pData; }
    Record_14026DF10* end() { return pData + nCount; }
};

struct D2DataTablesStrc
{
    char unk0x00[0x520];
    RecordArray_14026DF10 tRecords;         // 0x558
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

// 0x000000014026DF10
Record_14026DF10* sub_000000014026DF10(uint8_t nVersion, int bHigh, int nId, int nLevel)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    Record_14026DF10* pResult = nullptr;
    short nKey = bHigh ? 100 : 0;
    ++nLevel;
    for (Record_14026DF10& tRecord : pTables->tRecords)
    {
        if (tRecord.nId == nId && tRecord.nLevel == nLevel && tRecord.nKey == nKey)
        {
            pResult = &tRecord;
            break;
        }
    }
    return pResult;
}
