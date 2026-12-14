#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1402B5B70
{
    short nType;                   // 0x00
    char unk0x02[0x14C - 0x02];
    unsigned short nMin;                    // 0x14C
    unsigned short nMax;                    // 0x14E
};

struct D2DataTablesStrc
{
    char unk0x00[0x558];
    Record_1402B5B70* pRecords;             // 0x558
    unsigned long long nRecords;            // 0x560
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_0000000141E14C40[nVersion].pDataTables;
}

// Returns the first record of type 100 (or 0 when bFlag is clear) whose range holds nValue, or null.
// 0x00000001402B5B70
Record_1402B5B70* sub_00000001402B5B70(uint8_t nVersion, int bFlag, unsigned short nValue)
{
    Record_1402B5B70* pResult = nullptr;
    short nType = bFlag ? 100 : 0;
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    Record_1402B5B70* pEnd = pTables->pRecords + pTables->nRecords;
    for (Record_1402B5B70* pRecord = pTables->pRecords; pRecord != pEnd; ++pRecord)
    {
        if (pRecord->nMin <= nValue && pRecord->nMax >= nValue && pRecord->nType == nType)
        {
            pResult = pRecord;
            break;
        }
    }
    return pResult;
}
