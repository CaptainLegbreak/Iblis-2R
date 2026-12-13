#include "D2Assert.h"

struct D2StaticPathStrc
{
    char unk0x00[0x50];
    int n50;                              // 0x50
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x38 - 0x04];
    D2StaticPathStrc* pStaticPath;          // 0x38
};

// True when the unit's static path has 0x11 at +0x50.
// 0x0000000140284900
bool sub_0000000140284900(D2UnitStrc* pUnit)
{
    bool bResult = false;
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2StaticPathStrc* pPath = pUnit->pStaticPath;
    if (pPath && pPath->n50 == 0x11)
        bResult = true;
    return bResult;
}
