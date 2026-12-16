#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_14025C9E0
{
    char unk0x000[0x1C0];
};

struct D2DataTablesStrc
{
    char unk0x0000[0x15C0];
    Record_14025C9E0* pRecords;         // 0x15C0
    unsigned long long nRecords_15C8;       // 0x15C8
    char unk0x15D0[0x8];
    Record_14025C9E0* pBegin_15D8;          // 0x15D8
    Record_14025C9E0* pEnd_15E0;            // 0x15E0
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

// Whether record nIndex of the data version's 0x1C0-byte table at 0x15C0 (count at 0x15C8) exists and lies in the
// range [0x15D8, 0x15E0).
// 0x000000014025C9E0
bool sub_000000014025C9E0(uint8_t nVersion, int nIndex)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nIndex >= 0 && (unsigned long long)nIndex < pDataTables->nRecords_15C8)
    {
        Record_14025C9E0* pRecord = &pDataTables->pRecords[nIndex];
        if (pRecord >= pDataTables->pBegin_15D8 && pRecord < pDataTables->pEnd_15E0)
            return true;
    }
    return false;
}
