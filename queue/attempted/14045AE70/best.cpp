#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_14045AE70
{
    char unk0x00[0x18];
    int nDivisor;                           // 0x18
    char unk0x1C[0x84 - 0x1C];
};

struct D2DataTablesStrc
{
    char unk0x0000[0x1518];
    Record_14045AE70* pRecords_1518;        // 0x1518
    int nRecords_1520;                      // 0x1520
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

template <class T> inline const T& Max_14045AE70(const T& a, const T& b) { return a < b ? b : a; }
template <class T> inline const T& Min_14045AE70(const T& a, const T& b) { return b < a ? b : a; }

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_0000000141E14C40[nVersion].pDataTables;
}

// Divides the value by the divisor of record nLevel (clamped to the table) in the data version's 0x84-byte table at
// 0x1518 (count at 0x1520); returns the value unchanged when the divisor is zero.
// 0x000000014045AE70
int sub_000000014045AE70(uint8_t nVersion, uint8_t nLevel, int nValue)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    const int nZero = 0;
    const int nWanted = nLevel;
    const int nLast = pDataTables->nRecords_1520 - 1;
    const int nIndex = Min_14045AE70(Max_14045AE70(nWanted, nZero), nLast);
    Record_14045AE70* pRecord = &pDataTables->pRecords_1518[nIndex];
    if (pRecord && pRecord->nDivisor)
        return nValue / pRecord->nDivisor;
    return nValue;
}
