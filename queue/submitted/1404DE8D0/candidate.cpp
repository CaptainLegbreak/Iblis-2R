// ORs together the flags (+0x40) of every record in the data tables' id list at +0x500 whose kind (+0x1E)
// matches nKind (0 for any) and that sub_0000000140255660 confirms for the unit. 0 for no unit.
#include "D2Assert.h"

struct D2UnitStrc
{
    char a000[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1404DE8D0
{
    char a00[0x1E];
    unsigned short nKind;                   // 0x1E
    char a20[0x20];
    unsigned int nFlags;                    // 0x40
};

struct D2DataTables_1404DE8D0
{
    char a000[0x290];
    Record_1404DE8D0* pRecords;             // 0x290
    unsigned long long nRecords;            // 0x298
    char a2D8[0x4C8 - 0x2A0];
    short* pIds;                            // 0x4C8
    unsigned long long nIds;                // 0x4D0
};

struct D2DataTablesSlotStrc { D2DataTables_1404DE8D0* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

static __forceinline D2DataTables_1404DE8D0* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].tables;
}

static __forceinline Record_1404DE8D0* GetRecord_1404DE8D0(unsigned char nVersion, short nId)
{
    if (nId >= 0 && (unsigned long long)nId < GetTables(nVersion)->nRecords)
        return &GetTables(nVersion)->pRecords[nId];
    return nullptr;
}

unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nId);   // 0x0000000140255660

// 0x00000001404DE8D0
unsigned int sub_00000001404DE8D0(D2UnitStrc* pUnit, unsigned short nKind)
{
    unsigned int nFlags = 0;
    if (!pUnit)
        return 0;
    unsigned char nVersion = pUnit->tableIndex;
    D2DataTables_1404DE8D0* pTables = GetTables(nVersion);
    for (short *pId = pTables->pIds, *pEnd = pTables->pIds + pTables->nIds; pId != pEnd; ++pId)
    {
        int nId = *pId;
        Record_1404DE8D0* pRecord = GetRecord_1404DE8D0(nVersion, nId);
        if (!pRecord)
            continue;
        if (nKind && nKind != pRecord->nKind)
            continue;
        if (sub_0000000140255660(pUnit, nId))
            nFlags |= pRecord->nFlags;
    }
    return nFlags;
}
