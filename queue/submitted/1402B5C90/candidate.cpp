#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1402B5C90
{
    short nKey;                             // 0x00
    char pad2[0x10 - 0x2];
    int nLevel;                             // 0x10
    int nId;                                // 0x14
    char pad18[0x150 - 0x18];
};

struct RecordArray_1402B5C90
{
    Record_1402B5C90* pData;                // 0x00
    unsigned long long nCount;              // 0x08

    Record_1402B5C90* begin() { return pData; }
    Record_1402B5C90* end() { return pData + nCount; }
};

struct D2DataTablesStrc
{
    char unk0x00[0x558];
    RecordArray_1402B5C90 tRecords;         // 0x558
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

// 0x00000001402B5C90
Record_1402B5C90* sub_00000001402B5C90(uint8_t nVersion, int bHigh, int nId, int nLevel)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    Record_1402B5C90* pResult = nullptr;
    short nKey = bHigh ? 100 : 0;
    ++nLevel;
    for (Record_1402B5C90& tRecord : pTables->tRecords)
    {
        if (tRecord.nId == nId && tRecord.nLevel == nLevel && tRecord.nKey == nKey)
        {
            pResult = &tRecord;
            break;
        }
    }
    return pResult;
}
