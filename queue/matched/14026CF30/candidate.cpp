#include "D2Assert.h"

struct D2StaticPathStrc
{
    char unk0x00[0x5C];
    int nValue;                             // 0x5C
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x38 - 0x04];
    D2StaticPathStrc* pStaticPath;          // 0x38
};

// 0x000000014026CF30
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pStaticPath->nValue;
}
