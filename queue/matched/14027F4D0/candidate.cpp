#include "D2Assert.h"

struct D2StaticPathStrc
{
    char unk0x00[0x21];
    unsigned char nFlags;                   // 0x21
};

struct D2DynamicPathStrc
{
    char unk0x00[0x48];
    unsigned int dwFlags;                   // 0x48
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x38 - 0x04];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x38
        D2DynamicPathStrc* pDynamicPath;    // 0x38
    };
};

// 0x000000014027F4D0
unsigned int sub_000000014027F4D0(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nFlags;
    default:
        D2_ASSERT(pUnit->dwUnitType != 5);
        return pUnit->pDynamicPath->dwFlags & 2;
    }
}
