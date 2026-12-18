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
    bool bRoomNeedsUpdate;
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

int PATH_GetRoomNeedsUpdate(const struct D2DynamicPathStrc* pPath); // 0x0000000140343250

// 0x000000014034F7E0
int UNITS_GetRoomNeedsUpdate(const D2UnitStrc* pUnit)
{
#line 2608 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    const int nType = pUnit->dwUnitType;
    switch (nType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->bRoomNeedsUpdate;
    default:
#line 375 "D2Common\\src\\Units\\Units.cpp"
        D2_ASSERT(nType != 5);
        return PATH_GetRoomNeedsUpdate(pUnit->pDynamicPath);
    }
}
