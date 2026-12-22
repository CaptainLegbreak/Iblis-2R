#include "D2Assert.h"

struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char p04[0x84];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x98];
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
int sub_000000014029D900(D2UnitStrc* pUnit, unsigned int nEntry);   // 0x000000014029D900
// iblis: differs this caller tests only the low 32 bits of the result, so it was declared with an int here
extern int g_dwBitMasks[];   // 0x000000014165ABB0
extern int g_dwInvBitMasks[];   // 0x000000014165AC60
struct Tables_14029D1C0
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_14029D1C0* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct Record_1401B75D0
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

__forceinline Tables_14029D1C0* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30);
}

// Turns a unit's state on or off and marks the change for the clients. A state that hides something sets or clears the
// unit's flag for it.
// 0x000000014029D1C0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn)
{
    if (nState < 0)
        return;
    if (nState >= GetTables(GetVersion(pUnit))->nStates)
        return;
    D2StatListStrc* pStats = pUnit->stats;
    if (pStats && pStats->nFlags < 0 && nState < 511)
    {
        const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
        const unsigned long long nBit = static_cast<unsigned long long>(nState) & 31;
        const unsigned int nOld = StateBits(pStats)[nIndex];
        const unsigned int nMask = g_dwBitMasks[nBit];
        const unsigned int nWas = nOld & nMask;
        if (nOn)
            StateBits(pStats)[nIndex] = nMask | nOld;
        else
            StateBits(pStats)[nIndex] = nOld & g_dwInvBitMasks[nBit];
        if (!nWas && nOn || nWas && !nOn)
        {
            const unsigned char nVersion = pUnit->tableIndex;
            const unsigned long long nOffset = (GetTables(nVersion)->nStates + 31) / 32;
            StateBits(pStats)[nOffset + nIndex] |= nMask;
            Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
            if (nOn)
            {
                if (pRecord && (pRecord->nStateFlags & 2))
                    pUnit->secondaryFlags |= 8;
            }
            else
            {
                if (pRecord && (pRecord->nStateFlags & 2) && !sub_000000014029D900(pUnit, 17))
                    pUnit->secondaryFlags &= ~8u;
            }
        }
    }
    sub_00000001402AA2B0(pUnit);
}
