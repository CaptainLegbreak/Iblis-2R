#include <stdlib.h>
struct D2DynamicPathStrc
{
    char p00[0x2];
    unsigned short wPosX;                   // 0x02
    char p04[0x2];
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char p00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char p04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosX;
    return 0;
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosY;
    return 0;
}
#define ABS(n) abs(n)

// Whether a place is too far from a unit: more than 50 away on either axis.
// 0x00000001402F21E0
int sub_00000001402F21E0(D2UnitStrc* pUnit, unsigned short nX, unsigned short nY)
{
    return ABS(UNITS_GetXPosition(pUnit) - nX) > 50 || ABS(UNITS_GetYPosition(pUnit) - nY) > 50;
}
