// iblis: std:c++17
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct Room_140263330;
struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; char unknown[0x20-8]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2UnitStrc { int dwUnitType; char unknown[0x38-4]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; char gap[0x124-0x40]; unsigned int dwFlags; };
// PATH_GetX/YPosition from Codex Path.cpp (006488C0/00648900), inlined by LTCG.
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nY; }
// Coordinate accessors from Codex Units.cpp, preserving their original branches.
inline int UNITS_GetX(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: if (pUnit->pDynamicPath) return PATH_GetXPosition(pUnit->pDynamicPath); return 0; } }
inline int UNITS_GetY(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: if (pUnit->pDynamicPath) return PATH_GetYPosition(pUnit->pDynamicPath); return 0; } }
int sub_00000001403D4A30(void*,D2UnitStrc*,int,int,unsigned,unsigned,unsigned char,unsigned short); // 0x00000001403D4A30
inline int OffsetCoordinate(unsigned coordinate,unsigned target,unsigned char distance){return coordinate+((target<coordinate?1:-1)*distance);}
// 0x00000001403D4E40
int sub_00000001403D4E40(void* game,D2UnitStrc* unit,unsigned targetX,unsigned targetY,unsigned char distance,int mode,unsigned short mask){
 if(!unit)return 0;
 unsigned x=UNITS_GetX(unit);unsigned y=UNITS_GetY(unit);
 int newY=OffsetCoordinate(y,targetY,distance);
 int newX=OffsetCoordinate(x,targetX,distance);
 return sub_00000001403D4A30(game,unit,0,mode==1?15:2,newX,newY,1,mask);
}
