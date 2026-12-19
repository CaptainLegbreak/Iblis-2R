#include "D2Assert.h"
struct Unit140255130 { char unknown[0x1BD]; unsigned char nSlot; };
struct D2UnitStrc;
int* sub_0000000140255130(Unit140255130* pUnit); // 0x0000000140255130
void sub_00000001402AA2B0(D2UnitStrc* pUnit); // 0x00000001402AA2B0
struct D2DataTablesStrc { char unknown[0x2D0]; int nCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused08; };
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
extern int g_dwBitMasks[32]; // 0x000000014165ABB0
// 0x000000014029D440
void sub_000000014029D440(Unit140255130* pUnit, int nState)
{
    int* pBits = sub_0000000140255130(pUnit);
    if (pBits && nState >= 0)
    {
        D2_ASSERT(pUnit && pUnit->nSlot >= 1 && pUnit->nSlot <= 3);
        unsigned char nVersion = pUnit->nSlot;
        if (nState < g_aDataTables[nVersion].pDataTables->nCount)
        {
            unsigned long long nBit = nState;
            pBits[nBit >> 5] |= g_dwBitMasks[nBit & 31];
            sub_00000001402AA2B0(reinterpret_cast<D2UnitStrc*>(pUnit));
        }
    }
}
