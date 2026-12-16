// 0x00000001401093C0

#include "D2Assert.h"

struct StaticPath_1401093C0 {
    unsigned char pad00[8];
    int nX;   // 0x08
    int nY;   // 0x0C
};
struct DynamicPath_1401093C0 {
    unsigned char pad00[8];
    int nX;   // 0x08
    int nY;   // 0x0C
};

struct Unit_1401093C0 {
    int nUnitType;                              // 0x00
    unsigned char pad04[0x34];
    union {
        StaticPath_1401093C0* pStaticPath;      // 0x38
        DynamicPath_1401093C0* pDynamicPath;    // 0x38
    };
};

inline int GetX_1401093C0(Unit_1401093C0* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->nUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    }
    return pUnit->pDynamicPath->nX;
}

inline int GetY_1401093C0(Unit_1401093C0* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->nUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    }
    return pUnit->pDynamicPath->nY;
}

// Returns the squared distance between two units' positions.
// 0x00000001401093C0
int sub_00000001401093C0(Unit_1401093C0* pUnit1, Unit_1401093C0* pUnit2)
{
    int nDx = GetX_1401093C0(pUnit1) - GetX_1401093C0(pUnit2);
    int nDy = GetY_1401093C0(pUnit1) - GetY_1401093C0(pUnit2);
    return nDx * nDx + nDy * nDy;
}
