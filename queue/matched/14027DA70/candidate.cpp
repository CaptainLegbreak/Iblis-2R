#include "D2Assert.h"

typedef unsigned short uint16_t;

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    uint16_t nX;                          // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x38 - 0x04];
    D2StaticPathStrc* pStaticPath;          // 0x38
};

// 0x000000014027DA70
int sub_000000014027DA70(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pStaticPath->nX;
}
