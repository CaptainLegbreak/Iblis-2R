#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Triple_1402E2DC0
{
    double a;
    double b;
    double c;
};

struct Record_1402E2DC0
{
    char unk0x00[0x10];
    Triple_1402E2DC0 tValue;                // 0x10
    char unk0x28[0xF0 - 0x28];
};

struct D2DataTablesStrc
{
    char unk0x00[0x15A8];
    Record_1402E2DC0* pRecords_15A8;             // 0x15A8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// Copies a record's 24-byte value out (no range check).
// 0x00000001402E2DC0
void sub_00000001402E2DC0(uint8_t nVersion, unsigned int nId, void* pUnused, Triple_1402E2DC0* pOut)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    *pOut = g_aDataTables[nVersion].pDataTables->pRecords_15A8[nId].tValue;
}
