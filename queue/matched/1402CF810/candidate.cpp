// iblis: std:c++17
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1400F94C0;
struct StatList;
struct StatRecord;
struct Unit;
int sub_00000001402CD180(Unit *, int, int);   // 0x00000001402CD180
StatList* sub_00000001402CD720(Unit *, Unit *, int, int);   // 0x00000001402CD720
Record_1400F94C0* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int BaseStat(StatList *, int, StatRecord *);   // 0x0000000140250EA0
void sub_0000000140254130(unsigned char, StatList *, int, int, unsigned short);   // 0x0000000140254130

struct Record_1402CF810
{
    char aData[1];
};

struct D2DataTablesStrc
{
    char unk0x00[0x11E8];
    Record_1402CF810* pRecords_11E8;        // 0x11E8
    int nRecords_11E8;                      // 0x11F0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// The data tables of a version (1 to 3).
inline D2DataTablesStrc* GetDataTables_1402CF810(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Args_1402CF810
{
    int nUnk00;                             // 0x00
    int nId;                                // 0x04
    int nArg08;                             // 0x08
    int nArg0C;                             // 0x0C
};

// Same shape as 0x1402CF940 (stat 0x7E there), for stat 0x6B with the layer taken from the record id.
// 0x00000001402CF810
long long sub_00000001402CF810(uint8_t nVersion, long long nArg2, void* pArg3, void* pArg4, Args_1402CF810* pArgs, long long nArg6, int nArg7, int nArg8, int nArg9)
{
    if (!pArgs)
        return 0;
    int nValue = sub_00000001402CD180((Unit *)pArg4, pArgs->nArg08, pArgs->nArg0C);
    int nId = pArgs->nId;
    if (nId < 0 || nId >= GetDataTables_1402CF810(nVersion)->nRecords_11E8)
        return 0;
    StatList* pStatList = sub_00000001402CD720((Unit *)pArg3, (Unit *)pArg4, nArg8, nArg9);
    if (!pStatList)
        return 0;
    if (nArg7 != 0)
    {
        Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, 0x6b);
        if (pRecord == nullptr)
            nValue = 0;
        else
            nValue = BaseStat(pStatList, 0x6b0000 + (unsigned short)nId, (StatRecord *)pRecord);
        nValue = -nValue;
    }
    sub_0000000140254130(nVersion, pStatList, 0x6b, nValue, (unsigned short)nId);
    return 1;
}
