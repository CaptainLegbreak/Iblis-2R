#include "../../Source/Include/D2Assert.h"

struct Record_140115E50
{
    char aUnknown00[8];
    int nGroup;                         // 0x08
    char aUnknown0C[0xBC];
};

struct RecordTable_140115E50
{
    char aUnknown0000[0x12F8];
    Record_140115E50* pRecords;         // 0x12F8
    unsigned long long nRecords;        // 0x1300
};

struct RecordTableSlot_140115E50
{
    RecordTable_140115E50* pTable;
    void* pUnknown08;
};

struct D2DataTablesSlotStrc;
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

struct Entry_140115E50
{
    char aUnknown00[4];
    int nIndex;                         // 0x04
    char aUnknown08[4];
    int nOwnerId;                       // 0x0C
    char aUnknown10[0x20];
    Entry_140115E50* pNext;             // 0x30
};

struct sub_0000000140CEDC90_Link;
extern sub_0000000140CEDC90_Link* g_0000000141ED9CA8;   // 0x0000000141ED9CA8

struct Unit_140115E50
{
    char aUnknown000[8];
    int nUnitId;                        // 0x008
    char aUnknown00C[0x1B1];
    unsigned char nType;                // 0x1BD
};

inline Record_140115E50* GetRecord_140115E50(unsigned char nType, int nIndex)
{
    if (nIndex < 0)
        return nullptr;
    RecordTable_140115E50* pTable = ((RecordTableSlot_140115E50*)g_aDataTables)[nType].pTable;
    long long nAt = nIndex;
    if ((unsigned long long)nAt >= pTable->nRecords)
        return nullptr;
    return pTable->pRecords + nAt;
}

// Counts the entries the unit owns that have the index, or (when bSameGroup is set) whose record is in the same
// group as the index's record.
// 0x0000000140115E50
int sub_0000000140115E50(Unit_140115E50* pUnit, int nIndex, bool bSameGroup)
{
    Entry_140115E50* pEntry = (*(Entry_140115E50**)&g_0000000141ED9CA8);
    if (!pUnit)
        goto halt;
    {

    int nUnitId = pUnit->nUnitId;
    int nCount = 0;
    int nGroup = 0;
    if ((unsigned char)((pUnit->nType) - 1) > 2)
        goto halt;
    Record_140115E50* pRecord = GetRecord_140115E50((pUnit->nType), nIndex);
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
        Record_140115E50* pOther = GetRecord_140115E50((pUnit->nType), nEntryIndex);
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
