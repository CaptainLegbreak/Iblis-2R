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

void PATH_SetRoomNeedsUpdate(struct D2DynamicPathStrc* pPath, int bUpdate); // 0x0000000140342650

// 0x000000014034DCF0
void UNITS_SetRoomNeedsUpdate(D2UnitStrc* pUnit, int bUpdate)
{
#line 2629 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    const int nType = pUnit->dwUnitType;
    switch (nType)
    {
    case 2:
    case 4:
    case 5:
        pUnit->pStaticPath->bRoomNeedsUpdate = bUpdate != 0;
        return;
    default:
#line 375 "D2Common\\src\\Units\\Units.cpp"
        D2_ASSERT(nType != 5);
        PATH_SetRoomNeedsUpdate(pUnit->pDynamicPath, bUpdate);
        return;
    }
}
