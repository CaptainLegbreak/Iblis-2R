#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Vec_1402E1B10 { long long a; long long b; };
struct Record_1402E1B10 { char unk0x00[0x108]; Vec_1402E1B10 tValue; char unk0x118[0x8]; };

struct D2DataTablesStrc
{
    char unk0x00[0x1578];
    Record_1402E1B10* pRecords1578;         // 0x1578
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline Record_1402E1B10* GetRecord_1402E1B10(uint8_t nVersion, int nIndex)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return &g_aDataTables[nVersion].pDataTables->pRecords1578[nIndex];
}

// 0x00000001402E1B10
void sub_00000001402E1B10(uint8_t nVersion, int nIndex, Vec_1402E1B10* pOut)
{
    auto value = GetRecord_1402E1B10(nVersion, nIndex)->tValue;
    *pOut = value;
}
