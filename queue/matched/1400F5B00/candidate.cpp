#include "../../Source/Include/D2Assert.h"

struct Record_1400F5B00
{
    char aUnknown00[8];
    int nGroup;                         // 0x08
    char aUnknown0C[0xBC];
};

struct RecordTable_1400F5B00
{
    char aUnknown0000[0x12D8];
    Record_1400F5B00* pRecords;         // 0x12F8
    unsigned long long nRecords;        // 0x1300
};

struct RecordTableSlot_1400F5B00
{
    RecordTable_1400F5B00* pTable;
    void* pUnknown08;
};

struct D2DataTablesSlotStrc;
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

struct Entry_1400F5B00
{
    char aUnknown00[4];
    int nIndex;                         // 0x04
    char aUnknown08[4];
    int nOwnerId;                       // 0x0C
    char aUnknown10[0x20];
    Entry_1400F5B00* pNext;             // 0x30
};

struct sub_0000000140C6D100_Link;
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0

struct Unit_1400F5B00
{
    char aUnknown000[8];
    int nUnitId;                        // 0x008
    char aUnknown00C[0x1B1];
    unsigned char nType;                // 0x1BD
};

inline Record_1400F5B00* GetRecord_1400F5B00(unsigned char nType, int nIndex)
{
    if (nIndex < 0)
        return nullptr;
    RecordTable_1400F5B00* pTable = ((RecordTableSlot_1400F5B00*)g_aDataTables)[nType].pTable;
    long long nAt = nIndex;
    if ((unsigned long long)nAt >= pTable->nRecords)
        return nullptr;
    return pTable->pRecords + nAt;
}

// Counts the entries the unit owns that have the index, or (when bSameGroup is set) whose record is in the same
// group as the index's record.
// 0x00000001400F5B00
int sub_00000001400F5B00(Unit_1400F5B00* pUnit, int nIndex, bool bSameGroup)
{
    Entry_1400F5B00* pEntry = (*(Entry_1400F5B00**)&g_0000000141DEAAD0);
    if (!pUnit)
        goto halt;
    {

    int nUnitId = pUnit->nUnitId;
    int nCount = 0;
    int nGroup = 0;
    if ((unsigned char)((pUnit->nType) - 1) > 2)
        goto halt;
    Record_1400F5B00* pRecord = GetRecord_1400F5B00((pUnit->nType), nIndex);
    if (pRecord)
        nGroup = pRecord->nGroup;
    for (; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nOwnerId != nUnitId)
            continue;
        int nEntryIndex = pEntry->nIndex;
        if (nEntryIndex == nIndex)
        {
            ++nCount;
            continue;
        }
        if (!bSameGroup || !nGroup)
            continue;
        Record_1400F5B00* pOther = GetRecord_1400F5B00((pUnit->nType), nEntryIndex);
        if (pOther && pOther->nGroup == nGroup)
            ++nCount;
    }
    return nCount;
    }
halt:
    // the retail asserts of pUnit and of its type (1 to 3) share one halt
    D2_ASSERT(false);
    return 0;
}
