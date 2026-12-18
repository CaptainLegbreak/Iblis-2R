#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;
    int nClientX;
    int nClientY;
    int nGameX;
    int nGameY;
    unsigned char pad0018[8];
    unsigned char nDirection;
};

struct D2UnitStrc
{
    int dwUnitType;
    unsigned char pad0004[0x34];
    union
    {
        D2StaticPathStrc* pStaticPath;
        struct D2DynamicPathStrc* pDynamicPath;
    };
};

int PATH_GetClientCoordY(const struct D2DynamicPathStrc* pPath); // 0x0000000140341C20

// 0x000000014034AFB0
int UNITS_GetClientCoordY(const D2UnitStrc* pUnit)
{
#line 1882 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nClientY;
    default:
        return PATH_GetClientCoordY(pUnit->pDynamicPath);
    }
}
