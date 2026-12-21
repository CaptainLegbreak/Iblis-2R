// ORs together the flags (+0x40) of every record in the data tables' id list at +0x500 whose kind (+0x1E)
// matches nKind (0 for any) and that sub_000000014029D380 confirms for the unit. 0 for no unit.
#include "D2Assert.h"

struct D2UnitStrc
{
    char a000[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_14054D180
{
    char a00[0x1E];
    unsigned short nKind;                   // 0x1E
    char a20[0x20];
    unsigned int nFlags;                    // 0x40
};

struct D2DataTables_14054D180
{
    char a000[0x2C8];
    Record_14054D180* pRecords;             // 0x2C8
    unsigned long long nRecords;            // 0x2D0
    char a2D8[0x500 - 0x2D8];
    short* pIds;                            // 0x500
    unsigned long long nIds;                // 0x508
};

struct D2DataTablesSlotStrc { D2DataTables_14054D180* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

static __forceinline D2DataTables_14054D180* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].tables;
}

static __forceinline Record_14054D180* GetRecord_14054D180(unsigned char nVersion, short nId)
{
    if (nId >= 0 && (unsigned long long)nId < GetTables(nVersion)->nRecords)
        return &GetTables(nVersion)->pRecords[nId];
    return nullptr;
}

unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nId);   // 0x000000014029D380

// 0x000000014054D180
unsigned int sub_000000014054D180(D2UnitStrc* pUnit, unsigned short nKind)
{
    unsigned int nFlags = 0;
    if (!pUnit)
        return 0;
    unsigned char nVersion = pUnit->tableIndex;
    D2DataTables_14054D180* pTables = GetTables(nVersion);
    for (short *pId = pTables->pIds, *pEnd = pTables->pIds + pTables->nIds; pId != pEnd; ++pId)
    {
        int nId = *pId;
        Record_14054D180* pRecord = GetRecord_14054D180(nVersion, nId);
        if (!pRecord)
            continue;
        if (nKind && nKind != pRecord->nKind)
            continue;
        if (sub_000000014029D380(pUnit, nId))
            nFlags |= pRecord->nFlags;
    }
    return nFlags;
}
