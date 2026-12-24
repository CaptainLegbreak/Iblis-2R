#include <cstring>
#include "D2Assert.h"
struct D2ActiveRoomStrc;

struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; char unknown[0x20-8]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2UnitStrc { int dwUnitType; char unknown[0x38-4]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; char gap[0x124-0x40]; unsigned int dwFlags; };
// PATH_GetX/YPosition from Codex Path.cpp (006488C0/00648900), inlined by LTCG.
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nY; }
// Coordinate accessor bodies from Codex Units.cpp. Non-original captured-type argument models generic X and known-monster Y specialization without altering the verified layout.
inline int UNITS_GetX(D2UnitStrc* pUnit,int type) { switch(type) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: if (pUnit->pDynamicPath) return PATH_GetXPosition(pUnit->pDynamicPath); return 0; } }
inline int UNITS_GetY(D2UnitStrc* pUnit,int type) { switch(type) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: if (pUnit->pDynamicPath) return PATH_GetYPosition(pUnit->pDynamicPath); return 0; } }
struct Unit_14006C8A0;
struct Room_14006C8A0;
Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0*); // 0x000000014006C8A0
struct Unit_1401BC860;
int sub_00000001401BC420(Unit_1401BC860*,int,int,int,int,int); // 0x00000001401BC420
// non-original: returned opaque076480 pointer viewed as the unit-like prefix proved by this caller; no claim about original class name.
// 0x00000001401BD170
int sub_00000001401BD170(D2UnitStrc* unit,int a,int b){
 auto target=(D2UnitStrc*)sub_000000014006C8A0((Unit_14006C8A0*)unit);
 const int monsterType=1;
 if(!target)return 0;int type=target->dwUnitType;
 // non-original: DWORD representation equality preserves the observed type-check boundary; monster Y uses its dynamic path.
 if(memcmp(&type,&monsterType,sizeof monsterType)==0){int x=UNITS_GetX(target,type),y=UNITS_GetY(target,1);return sub_00000001401BC420((Unit_1401BC860*)unit,a,b,x,y,*(int*)((char*)target+4));}
 return 0;
}




