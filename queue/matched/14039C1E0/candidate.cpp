#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;char prePath[0x30];void* path;char pad[0x138];int cachedType;unsigned cachedKind;int width,height;};
inline int X(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x10);default:if(unit->path)return *(unsigned short*)((char*)unit->path+2);return 0;}}
inline int Y(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x14);default:if(unit->path)return *(unsigned short*)((char*)unit->path+6);return 0;}}

struct Coord{unsigned short x,y;};
// Non-original ABI-equivalent incoming8-byte carrier; the retail homes its first argument and reuses its low4 bytes for the packed destination coordinate.
union Carrier{void* unused;Coord point;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
int sub_0000000140246710(void*,D2ActiveRoomStrc*,Coord); // 0x0000000140246710
// 0x000000014039C1E0
void sub_000000014039C1E0(Carrier carrier,D2UnitStrc* unit,D2UnitStrc* target){D2_ASSERT(unit);D2_ASSERT(unit->dwUnitType!=5);if(!target)return;auto path=unit->path;if(!path)return;if(!UNITS_GetRoom(target))return;int y=Y(target);int x=X(target);auto room=UNITS_GetRoom(target);carrier.point.x=(unsigned short)x;carrier.point.y=(unsigned short)y;if(sub_0000000140246710(path,room,carrier.point))*(int*)((char*)path+0x34)=0;}
