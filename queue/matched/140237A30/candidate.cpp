#include <iso646.h>
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct Room_140263330;
struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; char unknown[0x20-8]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2UnitStrc { int dwUnitType; int dwClassId; char unknown[0x38-8]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; char gap[0x178-0x40];int cachedType,cachedClass,cachedSizeX,cachedSizeY; };
// PATH_GetX/YPosition from Codex Path.cpp (006488C0/00648900), inlined by LTCG.
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nY; }
// Coordinate accessors from Codex Units.cpp, preserving their original branches.
inline int UNITS_GetX(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: if (pUnit->pDynamicPath) return PATH_GetXPosition(pUnit->pDynamicPath); return 0; } }
inline int UNITS_GetY(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: if (pUnit->pDynamicPath) return PATH_GetYPosition(pUnit->pDynamicPath); return 0; } }
int sub_0000000140237600(D2UnitStrc*); // 0x0000000140237600
int sub_00000001402376B0(D2UnitStrc*); // 0x00000001402376B0
int UNITS_GetCollisionMask(D2UnitStrc* pUnit); // 0x0000000140237960
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x0000000140237CA0
void sub_0000000140264D50(D2ActiveRoomStrc* pRoom, int nX, int nY, int nWidth, int nHeight, int nMask); // 0x0000000140264D50
inline void UpdateSizeCache(D2UnitStrc* p){

if(p->cachedType!=p->dwUnitType or p->cachedClass!=p->dwClassId){p->cachedClass=p->dwClassId;p->cachedType=p->dwUnitType;p->cachedSizeX=sub_0000000140237600(p);p->cachedSizeY=sub_00000001402376B0(p);}}
inline int GetCachedSizeX(D2UnitStrc* p){UpdateSizeCache(p);return p->cachedSizeX;}
inline int GetCachedSizeY(D2UnitStrc* p){UpdateSizeCache(p);return p->cachedSizeY;}

// Clears the unit's footprint from its room's collision grid.
// 0x0000000140237A30
void sub_0000000140237A30(D2UnitStrc* pUnit)
{
    int nMask = UNITS_GetCollisionMask(pUnit);
    int nSizeY = GetCachedSizeY(pUnit);
    int nSizeX = GetCachedSizeX(pUnit);
    // non-original: an empty loop (no code is left of it), for the weight of nMask in the choice of registers
    if ((int)(long long)nMask)
    {
        for (int nOnce = 1; nOnce < 2; ++nOnce)
        {
        }
    }
    int nY = UNITS_GetY(pUnit);
    int nX = UNITS_GetX(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    sub_0000000140264D50(pRoom, nX, nY, nSizeX, nSizeY, nMask);
}
