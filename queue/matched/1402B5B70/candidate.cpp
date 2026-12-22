#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1402B5B70
{
    short nKey;                             // 0x00
    char pad2[0x10 - 0x2];
    char pad10[0x14C - 0x10];
    unsigned short nMin;                    // 0x14C
    unsigned short nMax;                    // 0x14E
};

struct RecordArray_1402B5B70
{
    Record_1402B5B70* pData;                // 0x00
    unsigned long long nCount;              // 0x08

    Record_1402B5B70* begin() { return pData; }
    Record_1402B5B70* end() { return pData + nCount; }
};

struct D2DataTablesStrc
{
    char unk0x00[0x558];
    RecordArray_1402B5B70 tRecords;         // 0x558
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

// 0x00000001402B5B70
Record_1402B5B70* sub_00000001402B5B70(uint8_t nVersion, int bHigh, unsigned short nLevel)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    Record_1402B5B70* pResult = nullptr;
    short nKey = bHigh ? 100 : 0;
    for (Record_1402B5B70& tRecord : pTables->tRecords)
    {
        if (tRecord.nMin <= nLevel && tRecord.nMax >= nLevel && tRecord.nKey == nKey)
        {
            pResult = &tRecord;
            break;
        }
    }
    return pResult;
}
