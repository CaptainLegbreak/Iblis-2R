#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1402B5AA0
{
    short nKey;                             // 0x00
    char unk0x02[0x02];
    int nId;                                // 0x04
    char unk0x08[0x14];
    int nLevel;                             // 0x1C
    char unk0x20[0x130];
};

struct Table_1402B5AA0
{
    int aIndex[0x156];                      // 0x000
    Record_1402B5AA0* pRecords;             // 0x558
    long long nRecords;                     // 0x560
};

struct D2DataTablesStrc;

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// Finds the record for nId with the matching key (0x64 when bAlt is set, else 0), keeping the last one whose level
// does not exceed nLevel. Null when the index marks the id absent.
// 0x00000001402B5AA0
Record_1402B5AA0* sub_00000001402B5AA0(uint8_t nType, int bAlt, int nId, int nLevel)
{
    D2_ASSERT(nType >= 1 && nType <= 3);
    Table_1402B5AA0* pTable = (Table_1402B5AA0*)g_aDataTables[nType].pDataTables;
    Record_1402B5AA0* pBest = nullptr;
    if (nId >= 0x100)
        return nullptr;
    short nKey = bAlt ? 0x64 : 0;
    if (pTable->aIndex[(long long)(bAlt ? 0x25C : 0x15C) + nId] < 0)
        return nullptr;
    Record_1402B5AA0* pEnd = pTable->pRecords + pTable->nRecords;
    for (Record_1402B5AA0* pRecord = pTable->pRecords; pRecord != pEnd; ++pRecord)
    {
        if (pRecord->nId == nId && pRecord->nKey == nKey)
        {
            if (pBest && pRecord->nLevel > nLevel)
                return pBest;
            pBest = pRecord;
        }
    }
    return pBest;
}
