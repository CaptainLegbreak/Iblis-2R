#include "D2Assert.h"

typedef unsigned short uint16_t;

struct D2StaticPathStrc
{
    char unk0x00[0x12];
    uint16_t nY;                          // 0x12
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x38 - 0x04];
    D2StaticPathStrc* pStaticPath;          // 0x38
};

// 0x0000000140236C40
int sub_0000000140236C40(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pStaticPath->nY;
}
