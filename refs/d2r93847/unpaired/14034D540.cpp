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
    unsigned char pad0000[0x38];
    D2StaticPathStrc* pStaticPath;
};

void DUNGEON_GameSubtileToClientCoords(int* pX, int* pY); // 0x0000000140334E00

// 0x000000014034D540
void UNITS_InitializeStaticPath(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
#line 2121 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    D2StaticPathStrc* pPath = pUnit->pStaticPath;
    pPath->nDirection = 0;
    pPath->nGameX = nX;
    pPath->nGameY = nY;
    pPath->pRoom = pRoom;
    int nClientX = nX;
    int nClientY = nY;
    DUNGEON_GameSubtileToClientCoords(&nClientX, &nClientY);
    pPath->nClientX = nClientX;
    pPath->nClientY = nClientY;
}
