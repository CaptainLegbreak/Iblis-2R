// 0x00000001404FE1F0  whether a position is farther than a range from the unit, on either axis
// mxl2012-d2r: "Movement checks (server, build 93847; move handlers 0x4f3c70, 0x4f6060, 0x4fe1f0, medium)".
// The position reads are CmnAccess.h's client X/Y accessors (line 1706), as in the verified 0x1401A9690.
// iblis: std:c++17
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
extern "C" int __cdecl abs(int nValue);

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
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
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

// 0x00000001404FE1F0
int sub_00000001404FE1F0(D2UnitStrc* pUnit, unsigned short nX, unsigned short nY, int nRange)
{
    return abs(UNITS_GetClientX(pUnit) - nX) > nRange || abs(UNITS_GetClientY(pUnit) - nY) > nRange;
}
