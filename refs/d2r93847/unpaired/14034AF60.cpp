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

int PATH_GetClientCoordX(const struct D2DynamicPathStrc* pPath); // 0x0000000140341C10

// 0x000000014034AF60
int UNITS_GetClientCoordX(const D2UnitStrc* pUnit)
{
#line 1859 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nClientX;
    default:
        return PATH_GetClientCoordX(pUnit->pDynamicPath);
    }
}
