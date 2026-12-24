// Fires a missile from the unit at the target position it resolves, but only when that position is known and
// lies within a hundred tiles of the unit.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; char unknown[0x20-8]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2UnitStrc { int dwUnitType; char unknown[0x38-4]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; };

inline int PATH_GetXPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nY; }
inline int UNITS_GetX(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: if (pUnit->pDynamicPath) return PATH_GetXPosition(pUnit->pDynamicPath); return 0; } }
inline int UNITS_GetY(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: if (pUnit->pDynamicPath) return PATH_GetYPosition(pUnit->pDynamicPath); return 0; } }

int sub_0000000140180A70(D2UnitStrc* pUnit, int* pX, int* pY); // 0x0000000140180A70
D2UnitStrc* sub_00000001401111A0(D2UnitStrc* pUnit, int nMissile, int nX, int nY, int nSkill, int nLevel, int nCastId, int nInput8, int nInput9); // 0x00000001401111A0

// 0x0000000140180C50
D2UnitStrc* sub_0000000140180C50(D2UnitStrc* pUnit, int nResult, int nValue, int nParam, int nUnk)
// iblis: differs the function returns the spawned missile from its last call, or null
{
    int nX;
    int nY;
    if (!sub_0000000140180A70(pUnit, &nX, &nY) || !nX || !nY)
        return 0;
    int nUnitY = UNITS_GetY(pUnit);
    int nUnitX = UNITS_GetX(pUnit);
    int nDx = nX - nUnitX;
    int nDy = nY - nUnitY;
    if (nDx * nDx + nDy * nDy > 10000)
        return 0;
    return sub_00000001401111A0(pUnit, nResult, nX, nY, nValue, nParam, nUnk, 0, 0);
}
