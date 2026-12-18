#include "D2Assert.h"
struct D2UnitStrc
{
    int dwUnitType;
    int dwClassId;
    unsigned char pad0008[0x11C];
    unsigned int dwFlags0124;
    unsigned char pad0128[0x95];
    unsigned char nDataSet;
};
struct D2HirelingTxt { unsigned char pad0000[0x8C]; signed char nEquivalentCharClass; };
const D2HirelingTxt* DATATBLS_GetHirelingTxtByClass(unsigned char, int, int); // 0x0000000140396730
// 0x00000001403473D0
int UNITS_GetHirelingEquivalentClass(D2UnitStrc* pUnit)
{
#line 223 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit && pUnit->dwUnitType == 1 && (pUnit->dwFlags0124 & 0x200))
    {
        unsigned char nDataSet = pUnit->nDataSet;
        const D2HirelingTxt* pHireling = DATATBLS_GetHirelingTxtByClass(nDataSet, nDataSet != 1, pUnit->dwClassId);
        if (pHireling && pHireling->nEquivalentCharClass >= 0)
            return pHireling->nEquivalentCharClass;
    }
    return 8;
}
