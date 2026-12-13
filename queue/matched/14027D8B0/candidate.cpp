#include "D2Assert.h"

struct D2StaticPathStrc
{
    char unk0x00[0x20];
    unsigned char nUnitSize;                // 0x20
};

struct D2DynamicPathStrc
{
    char unk0x00[0x80];
    float fUnitSize;                        // 0x80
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

// 0x000000014027D8B0
int sub_000000014027D8B0(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nUnitSize;
    default:
    {
        float fSize = !pUnit->pDynamicPath ? 0.0f : pUnit->pDynamicPath->fUnitSize;
        return (int)fSize;
    }
    }
}
