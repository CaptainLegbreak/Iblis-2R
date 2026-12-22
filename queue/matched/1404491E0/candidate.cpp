#include "D2Assert.h"
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Tables_1404491E0
{
    char _unk0x000[0x458];
    short* pStates;                         // 0x458
    long long nStates;                      // 0x460
    char _unk0x468[0x11F0 - 0x468];
    int nRecords;                           // 0x11F0
};

struct D2UnitStrc;
struct StatList;
struct StatRecord;
struct Record_1401B7560
{
    char _unk0x00[0x64];
    unsigned char nKind;                    // 0x64
};

struct Owner_1404491E0
{
    char _unk0x000[0x106];
    unsigned char nTableIndex;              // 0x106
};

struct Filter_1404491E0
{
    int nUnk00;                             // 0x00
    unsigned char nFlags;                   // 0x04
};

unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nIndex);   // 0x000000014029D380
struct Entry_140254A60;
struct Unit_140254A60;
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nId);   // 0x0000000140254A60
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250EA0(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
void sub_00000001404484B0(Owner_1404491E0* pOwner, D2UnitStrc* pUnit, StatList* pStatList, Filter_1404491E0* pFilter);   // 0x00000001404484B0

inline Tables_1404491E0* GetTables_1404491E0(unsigned char nSlot)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    return (Tables_1404491E0*)g_aDataTables[nSlot].pDataTables;
}

// For each state in the tables' list that the unit has, looks at its stat list's stat 350 and, when that names a
// record of kind 1, hands the state's stat list to 0x1404484B0.
// 0x00000001404491E0
void sub_00000001404491E0(Owner_1404491E0* pOwner, D2UnitStrc* pUnit, Filter_1404491E0* pFilter)
{
    if (!pFilter || !(pFilter->nFlags & 1))
        return;
    Tables_1404491E0* pTables = GetTables_1404491E0(pOwner->nTableIndex);
    for (short* pState = pTables->pStates, *pEnd = pState + pTables->nStates; pState != pEnd; ++pState)
    {
        int nState = *pState;
        if (!sub_000000014029D380(pUnit, nState))
            continue;
        StatList* pStatList = (StatList*)sub_0000000140254A60((Unit_140254A60*)pUnit, nState);
        if (!pStatList)
            continue;
        StatRecord* pRecord = sub_00000001400F94C0(pOwner->nTableIndex, 350);
        if (!pRecord)
            continue;
        int nValue = sub_0000000140250EA0(pStatList, 350 << 16, pRecord);
        if (nValue <= 0 || nValue >= GetTables_1404491E0(pOwner->nTableIndex)->nRecords)
            continue;
        Record_1401B7560* pEntry = sub_000000014006CD90(pOwner->nTableIndex, nValue);
        if (pEntry && pEntry->nKind == 1)
            sub_00000001404484B0(pOwner, pUnit, pStatList, pFilter);
    }
}
