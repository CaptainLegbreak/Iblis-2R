// iblis: std:c++17
// For a record flagged 0x20 with a positive first id below the table's count and a non-negative second value within
// its limit, removes the unit's overlays for the three ids starting at the record's first id.
#include "D2Assert.h"

struct D2UnitStrc
{
    char unk0x000[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1401B75D0
{
    char unk0x00[0xE];
    short nFirstId;                         // 0x0E
    unsigned char nFlags;                   // 0x10
    char unk0x11[7];
    short nValue;                           // 0x18
};
// iblis: differs the lookup is verified on opaque 0x44-byte records; only these fields are read here
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0

struct D2DataTablesStrc
{
    char unk0x0000[0x1268];
    int nRecords_1268;                           // 0x1268
    char unk0x126C[0x2C];
    int nValueLimit;                        // 0x1298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Unit;
void sub_00000001400E28D0(Unit* pUnit, int nValue, int nId);   // 0x00000001400E28D0

inline unsigned char GetVersion_1401CBE30(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

// 0x00000001401CBE30
void sub_00000001401CBE30(D2UnitStrc* pUnit, int nIndex)
{
    unsigned char nVersion = GetVersion_1401CBE30(pUnit);
    Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nIndex);
    if (!pRecord || !(pRecord->nFlags & 0x20) || pRecord->nFirstId <= 0)
        return;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    if (pRecord->nFirstId >= pTables->nRecords_1268)
        return;
    if (pRecord->nValue < 0 || pRecord->nValue > pTables->nValueLimit)
        return;
    for (int i = 0; i < 3; i++)
    {
        // its second argument is never read, so the link dropped it: which value the original passed isn't known
        sub_00000001400E28D0(reinterpret_cast<Unit*>(pUnit), pRecord->nValue, pRecord->nFirstId + i);
    }
}
