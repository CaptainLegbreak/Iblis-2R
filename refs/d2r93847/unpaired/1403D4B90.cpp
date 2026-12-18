#include "D2Assert.h"
// 0x00000001403D4B90
void ITEMMODS_UnpackItemModifier(int nPacked, int* pGroup, int* pIndex, int* pValue)
{
#line 424 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_ASSERT(pGroup && pIndex && pValue);
    const unsigned nLow = nPacked & 31;
    *pGroup = nLow / 3;
    *pIndex = nLow % 3;
    *pValue = (nPacked >> 5) & 31;
}
