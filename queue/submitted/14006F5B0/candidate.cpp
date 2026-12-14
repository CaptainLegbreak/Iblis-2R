#include "D2Assert.h"
struct Unit;
struct UnitView_14006F5B0 { int nType; int nClassId; int nUnitId; char aUnk0C[0x124-0x0C]; unsigned int dwFlags; };
int sub_000000014006ECC0(Unit* pUnit);   // 0x000000014006ECC0
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_000000014006EEE0(int, int);   // 0x000000014006EEE0
void sub_000000014006EE70(int nUnitId, int nUnitType);   // 0x000000014006EE70
// iblis: differs this caller passes the type as a full int
void sub_0000000140071550(Unit* pUnit);   // 0x0000000140071550
// 0x000000014006F5B0
Unit* sub_000000014006F5B0(Unit* pUnit)
{
    if (!sub_000000014006ECC0(pUnit))
    {
        UnitView_14006F5B0* pView = (UnitView_14006F5B0*)pUnit;
        Unit* pOther = sub_000000014006DD30(pView->nUnitId, pView->nType);
        D2_ASSERT(pOther != pUnit);
        if (pOther)
        {
            UnitView_14006F5B0* pOtherView = (UnitView_14006F5B0*)pOther;
            if (pOtherView->dwFlags & 0x200000)
                sub_000000014006EEE0(pOtherView->nUnitId, pOtherView->nType);
            else
                sub_000000014006EE70(pOtherView->nUnitId, pOtherView->nType);
            if (sub_000000014006ECC0(pUnit))
                return pUnit;
        }
        sub_0000000140071550(pUnit);
        pUnit = 0;
    }
    return pUnit;
}
