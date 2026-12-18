#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;
    D2CoordStrc tClientCoords;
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
int PATH_GetClientCoordY(const struct D2DynamicPathStrc* pPath); // 0x0000000140341C20

// 0x000000014034AED0
void UNITS_GetClientCoords(const D2UnitStrc* pUnit, D2CoordStrc* pCoords)
{
#line 1992 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    D2_ASSERT(pCoords);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoords = pUnit->pStaticPath->tClientCoords;
        break;
    default:
        pCoords->nX = PATH_GetClientCoordX(pUnit->pDynamicPath);
        pCoords->nY = PATH_GetClientCoordY(pUnit->pDynamicPath);
        break;
    }
}
