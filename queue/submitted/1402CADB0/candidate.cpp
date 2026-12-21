#include <cstdlib>
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct Room_1402AB0A0;
struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; char unknown[0x20-8]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2UnitStrc { int dwUnitType; int dwClassId; char unknown[0x38-8]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; char gap[0x178-0x40];int cachedType,cachedClass,cachedSizeX,cachedSizeY; };
// PATH_GetX/YPosition from Codex Path.cpp (006488C0/00648900), inlined by LTCG.
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nY; }
// Coordinate accessors from Codex Units.cpp, preserving their original branches.
inline int UNITS_GetX(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: if (pUnit->pDynamicPath) return PATH_GetXPosition(pUnit->pDynamicPath); return 0; } }
inline int UNITS_GetY(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: if (pUnit->pDynamicPath) return PATH_GetYPosition(pUnit->pDynamicPath); return 0; } }
int sub_000000014027E550(D2UnitStrc*); // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc*); // 0x000000014027E600
inline int UNITS_GetUnitSizeX(D2UnitStrc* p){if(p->cachedType!=p->dwUnitType||p->cachedClass!=p->dwClassId){p->cachedClass=p->dwClassId;p->cachedType=p->dwUnitType;p->cachedSizeX=sub_000000014027E550(p);p->cachedSizeY=sub_000000014027E600(p);}return p->cachedSizeX;}
struct D2CoordStrc
{
    int nX;
    int nY;
};
inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords) { pCoords->nX = UNITS_GetX(pUnit); pCoords->nY = UNITS_GetY(pUnit); }

// UNITS_GetDistanceToOtherUnit (D2MOO Units.cpp, 1.14d 0x006416D0).
// 0x00000001402CADB0
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2)
{
    int nDistanceX = abs(UNITS_GetX(pUnit2) - UNITS_GetX(pUnit1));
    int nDistanceY = abs(UNITS_GetY(pUnit2) - UNITS_GetY(pUnit1));

    int nSize = UNITS_GetUnitSizeX(pUnit1) / -2 - UNITS_GetUnitSizeX(pUnit2) / 2;

    int nX = nSize + nDistanceX;
    int nY = nSize + nDistanceY;

    if (nX < 0)
        nX = 0;
    if (nY < 0)
        nY = 0;

    if (nX > nY)
        return (nY + 2 * nX) / 2;
    return (nX + 2 * nY) / 2;
}
