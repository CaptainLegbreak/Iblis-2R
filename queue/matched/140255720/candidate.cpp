#include "D2Assert.h"
struct Unit14020F2F0 { char unknown[0x1BD]; unsigned char nSlot; };
struct D2UnitStrc;
int* sub_000000014020F2F0(Unit14020F2F0* pUnit); // 0x000000014020F2F0
void sub_0000000140262540(D2UnitStrc* pUnit); // 0x0000000140262540
struct D2DataTablesStrc { char unknown[0x298]; int nCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused08; };
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
extern int g_dwBitMasks[32]; // 0x0000000141578EC0
// 0x0000000140255720
void sub_0000000140255720(Unit14020F2F0* pUnit, int nState)
{
    int* pBits = sub_000000014020F2F0(pUnit);
    if (pBits && nState >= 0)
    {
        D2_ASSERT(pUnit && pUnit->nSlot >= 1 && pUnit->nSlot <= 3);
        unsigned char nVersion = pUnit->nSlot;
        if (nState < g_aDataTables[nVersion].pDataTables->nCount)
        {
            unsigned long long nBit = nState;
            pBits[nBit >> 5] |= g_dwBitMasks[nBit & 31];
            sub_0000000140262540(reinterpret_cast<D2UnitStrc*>(pUnit));
        }
    }
}
