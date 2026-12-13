#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1401B7560
{
    char unk0x000[0x184];
    short nValue;                           // 0x184
    char unk0x186[0x2EC - 0x186];
};

struct D2DataTablesStrc
{
    char unk0x00[0x11E8];
    Record_1401B7560* pRecords_11E8;        // 0x11E8
    unsigned long long nRecords_11F0;       // 0x11F0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_0000000141E14C40[nVersion].pDataTables;
}

// Returns the positive 16-bit value at 0x184 of record nIndex in the data version's 0x2EC-byte table at 0x11E8
// (count at 0x11F0), or 20 when the index is out of range or the value is not positive.
// 0x00000001401B7560
int sub_00000001401B7560(uint8_t nVersion, int nIndex)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nIndex >= 0 && (unsigned long long)nIndex < pDataTables->nRecords_11F0)
    {
        int nValue = pDataTables->pRecords_11E8[nIndex].nValue;
        if (nValue > 0)
            return nValue;
    }
    return 20;
}
