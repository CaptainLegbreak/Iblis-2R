// 0x0000000140325200  (D2R-only)
// The unit-to-coordinates form of D2Common_10399 (D2MOO Units.cpp, 1.14d 0x00641530): the walking distance from
// a unit (size from 0x14034B580) to a point with a given size, through the 8x8 near-distance table for close points.
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
extern "C" int __cdecl abs(int nValue);
int sub_000000014034B580(D2UnitStrc* pUnit);   // 0x000000014034B580

extern const int gnNearDistanceTable_0000000141CFDA00[64];   // 0x0000000141CFDA00

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x0000000140325200
int sub_0000000140325200_GetDistanceToCoordinates(D2UnitStrc* pUnit, int nX, int nY, int nSize)
{
    const int nAbsoluteXDiff = abs(nX - UNITS_GetClientX(pUnit));
    const int nAbsoluteYDiff = abs(nY - UNITS_GetClientY(pUnit));

    const int nUnitSize = sub_000000014034B580(pUnit);
    if (nAbsoluteXDiff >= 8 || nAbsoluteYDiff >= 8 || nUnitSize >= 4 || nSize >= 4)
    {
        const int nSizeDiff = abs(nUnitSize / 2 + nSize / 2);

        int nDistX = nAbsoluteXDiff - nSizeDiff;
        int nDistY = nAbsoluteYDiff - nSizeDiff;
        if (nDistX < 0)
        {
            nDistX = 0;
        }

        if (nDistY < 0)
        {
            nDistY = 0;
        }

        if (nDistX > nDistY)
        {
            return nDistY + 2 * nDistX;
        }

        return nDistX + 2 * nDistY;
    }

    int nDist = gnNearDistanceTable_0000000141CFDA00[nAbsoluteXDiff + 8 * nAbsoluteYDiff];
    if (nDist < 0)
    {
        return 0;
    }

    if (nUnitSize == 3 || nSize == 3)
    {
        --nDist;
    }

    if (nDist < 0)
    {
        nDist = 0;
    }

    if (nUnitSize <= 1 || nSize <= 1)
    {
        ++nDist;
    }

    return nDist;
}
