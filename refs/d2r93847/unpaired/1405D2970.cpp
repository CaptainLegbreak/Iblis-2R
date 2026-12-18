// 0x00000001405D2970  Source/D2Game/Ai/AiPet.cpp
// D2R-only (pet AI). Squared distance from a unit to a point. The unit position reads are the inline accessors of
// CmnAccess.h (the shape of the verified 0x140522CD0); unit and path names follow D2MOO (MIT), layout is x64.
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

// 0x00000001405D2970
int sub_00000001405D2970_GetDistanceSquared(D2UnitStrc* pUnit, int nX, int nY)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);

    int nUnitX;
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        nUnitX = pUnit->pStaticPath->nX;
        break;
    default:
        nUnitX = pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
        break;
    }

    const int nDeltaX = nUnitX - nX;

    int nUnitY = 0;
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nUnitY = pUnit->pStaticPath->nY;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            nUnitY = PATH_GetYPosition(pUnit->pDynamicPath);
        }
        break;
    }

    const int nDeltaY = nUnitY - nY;
    return nDeltaX * nDeltaX + nDeltaY * nDeltaY;
}
