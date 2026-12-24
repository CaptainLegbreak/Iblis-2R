#include "D2Assert.h"
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Tables_1403FDD50
{
    char _unk0x000[0x420];
    short* pStates;                         // 0x420
    long long nStates;                      // 0x428
    char _unk0x468[0x11B8 - 0x430];
    int nRecords;                           // 0x11B8
};

struct D2UnitStrc;
struct StatList;
struct StatRecord;
struct Record_1401B7560
{
    char _unk0x00[0x64];
    unsigned char nKind;                    // 0x64
};

struct Owner_1403FDD50
{
    char _unk0x000[0x106];
    unsigned char nTableIndex;              // 0x106
};

struct Filter_1403FDD50
{
    int nUnk00;                             // 0x00
    unsigned char nFlags;                   // 0x04
};

unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nIndex);   // 0x0000000140255660
struct Entry_14020EC20;
struct Unit_14020EC20;
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20* pUnit, int nId);   // 0x000000014020EC20
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
void sub_00000001403FD1F0(Owner_1403FDD50* pOwner, D2UnitStrc* pUnit, StatList* pStatList, Filter_1403FDD50* pFilter);   // 0x00000001403FD1F0
void SKILLS_ApplyProgressiveElementalDamage(D2UnitStrc* pUnit, StatList* pStatList, Filter_1403FDD50* pFilter);   // 0x00000001403FD4D0
void SKILLS_ApplyProgressiveElementalConversion(Owner_1403FDD50* pOwner, D2UnitStrc* pUnit, StatList* pStatList, Filter_1403FDD50* pFilter);   // 0x00000001403FD7C0

inline Tables_1403FDD50* GetTables_1403FDD50(unsigned char nSlot)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    return (Tables_1403FDD50*)g_aDataTables[nSlot].pDataTables;
}

// For each state in the tables' list that the unit has, looks at its stat list's stat 350 and, when that names a
// record of kind 2, 3 or 4, hands the state's stat list to that kind's function.
// 0x00000001403FDD50
void sub_00000001403FDD50(Owner_1403FDD50* pOwner, D2UnitStrc* pUnit, Filter_1403FDD50* pFilter)
{
    if (!pFilter || !(pFilter->nFlags & 1))
        return;
    Tables_1403FDD50* pTables = GetTables_1403FDD50(pOwner->nTableIndex);
    for (short* pState = pTables->pStates, *pEnd = pState + pTables->nStates; pState != pEnd; ++pState)
    {
        int nState = *pState;
        if (!sub_0000000140255660(pUnit, nState))
            continue;
        StatList* pStatList = (StatList*)sub_000000014020EC20((Unit_14020EC20*)pUnit, nState);
        if (!pStatList)
            continue;
        StatRecord* pRecord = sub_00000001400DD5D0(pOwner->nTableIndex, 350);
        if (!pRecord)
            continue;
        int nValue = sub_000000014020BB00(pStatList, 350 << 16, pRecord);
        if (nValue <= 0 || nValue >= GetTables_1403FDD50(pOwner->nTableIndex)->nRecords)
            continue;
        Record_1401B7560* pEntry = sub_0000000140067390(pOwner->nTableIndex, nValue);
        if (!pEntry)
            continue;
        switch (pEntry->nKind)
        {
        case 2:
            sub_00000001403FD1F0(pOwner, pUnit, pStatList, pFilter);
            break;
        case 3:
            SKILLS_ApplyProgressiveElementalDamage(pUnit, pStatList, pFilter);
            break;
        case 4:
            SKILLS_ApplyProgressiveElementalConversion(pOwner, pUnit, pStatList, pFilter);
            break;
        }
    }
}
