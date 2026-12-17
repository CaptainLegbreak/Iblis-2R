
## 2r-lanes0709-esk (esk), 2026-12-16 19:29:20

Reconstructed unit coordinate movement wrapper. Actual Codex PATH_GetX/YPosition assert getters, Units switch2/4/5, exact first125 bytes including source/target registerroles. 225 vs227 bytes: original independently negates distance for X/Y and chooses CMOVB, candidate shares one negative then uses CMOVAE, final argument moves differ. Swapped local declaration order, reversed ternary predicates, explicit offset ifs, inline offset helper, multiplication by signed direction, C++17 all225. No fake uses/volatile/padding. Callee prototype inferred from original8 argument setup.

Preserved honest source (size-only distance gives no best.cpp):
```cpp
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct Room_1402AB0A0;
struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; char unknown[0x20-8]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2UnitStrc { int dwUnitType; char unknown[0x38-4]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; char gap[0x124-0x40]; unsigned int dwFlags; };
// PATH_GetX/YPosition from Codex Path.cpp (006488C0/00648900), inlined by LTCG.
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nY; }
// Coordinate accessors from Codex Units.cpp, preserving their original branches.
inline int UNITS_GetX(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: if (pUnit->pDynamicPath) return PATH_GetXPosition(pUnit->pDynamicPath); return 0; } }
inline int UNITS_GetY(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: if (pUnit->pDynamicPath) return PATH_GetYPosition(pUnit->pDynamicPath); return 0; } }
int sub_000000014042C800(void*,D2UnitStrc*,int,int,unsigned,unsigned,unsigned char,unsigned short); // 0x000000014042C800
inline int OffsetCoordinate(unsigned coordinate,unsigned target,unsigned char distance){return coordinate+(target<coordinate?distance:-int(distance));}
// 0x000000014042CC10
int sub_000000014042CC10(void* game,D2UnitStrc* unit,unsigned targetX,unsigned targetY,unsigned char distance,int mode,unsigned short mask){
 if(!unit)return 0;
 unsigned x=UNITS_GetX(unit);unsigned y=UNITS_GetY(unit);
 int newY=OffsetCoordinate(y,targetY,distance);
 int newX=OffsetCoordinate(x,targetX,distance);
 return sub_000000014042C800(game,unit,0,mode==1?15:2,newX,newY,1,mask);
}

```
