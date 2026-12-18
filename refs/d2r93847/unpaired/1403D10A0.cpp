#include "D2Assert.h"
struct D2UnitStrc;
struct D2PropertyStrc { int nCode; int nLayer; int nMin; int nMax; };
int ITEMMODS_RollPropertyValue(D2UnitStrc*, int, int); // 0x00000001403D5860
int sub_00000001403D5940(unsigned char, int, D2UnitStrc*, D2UnitStrc*, const D2PropertyStrc*, int, short, unsigned short, int, int, int, void*); // 0x00000001403D5940
// 0x00000001403D10A0
int sub_00000001403D10A0(unsigned char nDataSet, int nOp, D2UnitStrc* pOwner, D2UnitStrc* pItem, const D2PropertyStrc* pProperty, int bSet, short nStat, const D2PropertyStrc*, int nValue, int nState, int nFlags, void* pContext)
{
    if (!pProperty)
    {
#line 2794 "D2Common\\src\\Items\\ItemMods.cpp"
        D2_ASSERT(pProperty);
        return 0;
    }
    if (!nValue)
        nValue = ITEMMODS_RollPropertyValue(pItem, pProperty->nMin, pProperty->nMax);
    const int nLayer = pProperty->nLayer;
    return sub_00000001403D5940(nDataSet, nOp, pOwner, pItem, pProperty, bSet, nStat, static_cast<unsigned short>(nLayer), nValue, nState, nFlags, pContext);
}
