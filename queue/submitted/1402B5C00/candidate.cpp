#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1402B5C00
{
    short nKey;                             // 0x00
    char pad2[0x8 - 0x2];
    int nId;                                // 0x08
    char padC[0x150 - 0xC];
};

struct RecordArray_1402B5C00
{
    Record_1402B5C00* pData;                // 0x00
    unsigned long long nCount;              // 0x08

    Record_1402B5C00* begin() { return pData; }
    Record_1402B5C00* end() { return pData + nCount; }
};

struct D2DataTablesStrc
{
    char unk0x00[0x558];
    RecordArray_1402B5C00 tRecords;         // 0x558
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

// 0x00000001402B5C00
Record_1402B5C00* sub_00000001402B5C00(uint8_t nVersion, int bHigh, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    Record_1402B5C00* pResult = nullptr;
    short nKey = bHigh ? 100 : 0;
    for (Record_1402B5C00& tRecord : pTables->tRecords)
    {
        if (tRecord.nId == nId && tRecord.nKey == nKey)
        {
            pResult = &tRecord;
            break;
        }
    }
    return pResult;
}
