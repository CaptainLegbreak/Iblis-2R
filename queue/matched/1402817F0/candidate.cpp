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
int sub_0000000140281670(D2UnitStrc*,int,int,int); // 0x0000000140281670
inline int GetCachedSizeX(D2UnitStrc* p){if(p->cachedType!=p->dwUnitType||p->cachedClass!=p->dwClassId){p->cachedClass=p->dwClassId;p->cachedType=p->dwUnitType;p->cachedSizeX=sub_0000000140237600(p);p->cachedSizeY=sub_00000001402376B0(p);}return p->cachedSizeX;}
// 0x00000001402817F0
int sub_00000001402817F0(D2UnitStrc* first,D2UnitStrc* second){int size=GetCachedSizeX(second);int y=UNITS_GetY(second);int x=UNITS_GetX(second);return sub_0000000140281670(first,x,y,size);}
