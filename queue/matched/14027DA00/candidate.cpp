#include "D2Assert.h"

typedef unsigned short uint16_t;

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    uint16_t nX;                          // 0x10
    uint16_t nY;                          // 0x12
    char unk0x14[0x70 - 0x14];
    void* p70;                            // 0x70
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x38 - 0x04];
    D2StaticPathStrc* pStaticPath;          // 0x38
};

// Sets the static path's coordinates and clears its pointer at +0x70.
// 0x000000014027DA00
void sub_000000014027DA00(D2UnitStrc* pUnit, uint16_t nX, uint16_t nY)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2StaticPathStrc* pPath = pUnit->pStaticPath;
    if (pPath)
    {
        pPath->nX = nX;
        pPath->nY = nY;
        pPath->p70 = nullptr;
    }
}
