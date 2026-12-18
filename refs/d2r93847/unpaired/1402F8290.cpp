// 0x00000001402F8290  STATLIST_ExpireUnitStatlist (D2MOO D2StatList.cpp): expires the item's extended stat list
// mxl2012-d2r: "Detach (target, item): takes the item's stat list out of its owner (0x2f6e50)".
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListExStrc;

D2StatListExStrc* UNITS_GetStatListEx(D2UnitStrc* pUnit);   // 0x000000014034B870
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int sub_00000001402F6E50(unsigned char nDataFlag, void* pArg);   // 0x00000001402F6E50

// 0x00000001402F8290
void STATLIST_ExpireUnitStatlist(D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
#line 3631 "D2Common\\src\\Stats\\Stats.cpp"
    D2_ASSERT(pItem);
    if (!pItem)
    {
        return;
    }

    D2StatListExStrc* pStatListEx = UNITS_GetStatListEx(pItem);
    if (pStatListEx)
    {
        sub_00000001402F6E50(UNITS_GetDataSet(pItem), pStatListEx);
    }
}
