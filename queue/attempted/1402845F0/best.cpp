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
int sub_00000001402CACE0(D2UnitStrc* first,D2UnitStrc* second); // 0x00000001402CACE0
int sub_0000000140284760(D2UnitStrc*,int,int,int,int); // 0x0000000140284760
inline int GetCachedSizeX(D2UnitStrc* p){if(p->cachedType!=p->dwUnitType||p->cachedClass!=p->dwClassId){p->cachedClass=p->dwClassId;p->cachedType=p->dwUnitType;p->cachedSizeX=sub_000000014027E550(p);p->cachedSizeY=sub_000000014027E600(p);}return p->cachedSizeX;}
inline int GetCachedSizeY(D2UnitStrc* p){if(p->cachedType!=p->dwUnitType||p->cachedClass!=p->dwClassId){p->cachedClass=p->dwClassId;p->cachedType=p->dwUnitType;p->cachedSizeX=sub_000000014027E550(p);p->cachedSizeY=sub_000000014027E600(p);}return p->cachedSizeY;}
// 0x00000001402845F0
int sub_00000001402845F0(D2UnitStrc* first,D2UnitStrc* second){if(!second||second->dwUnitType!=2)return 0;if(!sub_00000001402CACE0(first,second))return 1;int sizeY=GetCachedSizeY(second);int sizeX=GetCachedSizeX(second);int x=UNITS_GetX(second);int y=UNITS_GetY(second);return sub_0000000140284760(first,x,y,sizeX,sizeY);}
