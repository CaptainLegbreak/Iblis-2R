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
int sub_000000014027E8B0(D2UnitStrc* pUnit); // 0x000000014027E8B0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x000000014027EBF0
void sub_00000001402ACAC0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nWidth, int nHeight, int nMask); // 0x00000001402ACAC0
inline void UpdateSizeCache(D2UnitStrc* p){if(p->cachedType!=p->dwUnitType||p->cachedClass!=p->dwClassId){p->cachedClass=p->dwClassId;p->cachedType=p->dwUnitType;p->cachedSizeX=sub_000000014027E550(p);p->cachedSizeY=sub_000000014027E600(p);}}
inline int GetCachedSizeX(D2UnitStrc* p){UpdateSizeCache(p);return p->cachedSizeX;}
inline int GetCachedSizeY(D2UnitStrc* p){UpdateSizeCache(p);return p->cachedSizeY;}

// Clears the unit's footprint from its room's collision grid.
// 0x000000014027E980
void sub_000000014027E980(D2UnitStrc* pUnit)
{
    int nMask = sub_000000014027E8B0(pUnit);
    int nSizeY = GetCachedSizeY(pUnit);
    int nSizeX = GetCachedSizeX(pUnit);
    int nY = UNITS_GetY(pUnit);
    int nX = UNITS_GetX(pUnit);
    sub_00000001402ACAC0(UNITS_GetRoom(pUnit), nX, nY, nSizeX, nSizeY, nMask);
}
