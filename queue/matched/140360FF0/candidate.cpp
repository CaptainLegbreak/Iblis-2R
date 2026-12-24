#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;char prePath[0x30];void* path;char pad[0x138];int cachedType;unsigned cachedKind;int width,height;};
inline int X(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x10);default:if(unit->path)return *(unsigned short*)((char*)unit->path+2);return 0;}}
inline int Y(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x14);default:if(unit->path)return *(unsigned short*)((char*)unit->path+6);return 0;}}

struct Location{D2ActiveRoomStrc* room;int x,y;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
void sub_0000000140360AC0(D2UnitStrc*,void*,Location*,int); // 0x0000000140360AC0
// 0x0000000140360FF0
void sub_0000000140360FF0(D2UnitStrc* unit,void* data,int flag){Location location;location.room=UNITS_GetRoom(unit);location.x=X(unit);location.y=Y(unit);sub_0000000140360AC0(unit,data,&location,flag);}
