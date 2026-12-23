// Ends every state of a unit that is in the same group as the given one (that one itself only when asked), with its stat
// list. Returns whether there was any.
#include "D2Assert.h"
struct D2UnitStrc
{
    char unk0x000[0x1BD];
    unsigned char tableIndex;                // 0x1BD
};
struct Record_1401B75D0
{
    char unk0x00[0x1E];
    unsigned short nGroup;                  // 0x1E
    char unk0x20[0x24];
};
struct D2DataTablesStrc
{
    char unk0x000[0x2C8];
    Record_1401B75D0* pStates;              // 0x2C8
    int nFlagCount;                          // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct Entry_140254A60
{
    char unk0x00[0x1C];
    int state;                              // 0x1C
};
struct List;
struct Unit_140254A60;
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_0000000140252850(unsigned char nVersion, void* pList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x0000000140253270
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nState);   // 0x0000000140254A60
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380

inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}
inline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// 0x00000001403B04B0
int sub_00000001403B04B0(D2UnitStrc* pUnit, int nState, int bSelf)
{
    const unsigned char nVersion = GetVersion(pUnit);
    Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
    if (!pRecord)
        return 0;
    const unsigned short nGroup = pRecord->nGroup;
    if (!nGroup)
        return 0;
    int bResult = 0;
    const int nStates = GetDataTables(nVersion)->nFlagCount;
    for (int i = 0; i < nStates; ++i)
    {
        if (i == nState && !bSelf)
            continue;
        if (sub_00000001401B75D0(nVersion, i)->nGroup != nGroup)
            continue;
        if (!sub_000000014029D380(pUnit, i))
            continue;
        bResult = 1;
        sub_000000014029D1C0((D2UnitStrc*)pUnit, i, 0);
        Entry_140254A60* pList = sub_0000000140254A60((Unit_140254A60*)pUnit, i);
        if (pList)
        {
            sub_0000000140252850(GetVersion(pUnit), pList);
            if (pList->state >= 0)
                STATLIST_FreeStatList(nVersion, (List*)pList);
        }
    }
    return bResult;
}
