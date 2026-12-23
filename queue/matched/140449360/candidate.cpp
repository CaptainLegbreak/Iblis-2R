#include "D2Assert.h"
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Tables_140449360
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

struct Owner_140449360
{
    char _unk0x000[0x106];
    unsigned char nTableIndex;              // 0x106
};

struct Filter_140449360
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
void sub_0000000140448800(Owner_140449360* pOwner, D2UnitStrc* pUnit, StatList* pStatList, Filter_140449360* pFilter);   // 0x0000000140448800
void sub_0000000140448AE0(D2UnitStrc* pUnit, StatList* pStatList, Filter_140449360* pFilter);   // 0x0000000140448AE0
void sub_0000000140448DD0(Owner_140449360* pOwner, D2UnitStrc* pUnit, StatList* pStatList, Filter_140449360* pFilter);   // 0x0000000140448DD0

inline Tables_140449360* GetTables_140449360(unsigned char nSlot)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    return (Tables_140449360*)g_aDataTables[nSlot].pDataTables;
}

// For each state in the tables' list that the unit has, looks at its stat list's stat 350 and, when that names a
// record of kind 2, 3 or 4, hands the state's stat list to that kind's function.
// 0x0000000140449360
void sub_0000000140449360(Owner_140449360* pOwner, D2UnitStrc* pUnit, Filter_140449360* pFilter)
{
    if (!pFilter || !(pFilter->nFlags & 1))
        return;
    Tables_140449360* pTables = GetTables_140449360(pOwner->nTableIndex);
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
        if (nValue <= 0 || nValue >= GetTables_140449360(pOwner->nTableIndex)->nRecords)
            continue;
        Record_1401B7560* pEntry = sub_000000014006CD90(pOwner->nTableIndex, nValue);
        if (!pEntry)
            continue;
        switch (pEntry->nKind)
        {
        case 2:
            sub_0000000140448800(pOwner, pUnit, pStatList, pFilter);
            break;
        case 3:
            sub_0000000140448AE0(pUnit, pStatList, pFilter);
            break;
        case 4:
            sub_0000000140448DD0(pOwner, pUnit, pStatList, pFilter);
            break;
        }
    }
}
