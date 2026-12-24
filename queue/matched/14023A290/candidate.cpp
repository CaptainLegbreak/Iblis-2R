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
struct FixedCoord {unsigned x,y;};
void sub_0000000140244D00(FixedCoord,FixedCoord,FixedCoord*,int*); // 0x0000000140244D00
// Unit subtile centers converted to16.16 positions, returning the computed six-bit direction.
// 0x000000014023A290
unsigned char sub_000000014023A290(D2UnitStrc* unit,int targetX,int targetY){int x=UNITS_GetX(unit);int y=UNITS_GetY(unit);FixedCoord start={unsigned((x<<16)+0x8000),unsigned((y<<16)+0x8000)};FixedCoord target={unsigned((targetX<<16)+0x8000),unsigned((targetY<<16)+0x8000)};FixedCoord delta;int direction;sub_0000000140244D00(start,target,&delta,&direction);return direction;}
