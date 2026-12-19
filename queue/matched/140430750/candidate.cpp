#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;char prePath[0x30];void* path;char pad[0x138];int cachedType;unsigned cachedKind;int width,height;};
inline int X(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x10);default:if(unit->path)return *(unsigned short*)((char*)unit->path+2);return 0;}}
inline int Y(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x14);default:if(unit->path)return *(unsigned short*)((char*)unit->path+6);return 0;}}

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
// Non-original partial quest action payload: observed fields and trailing null pointer.
struct SpawnArgs_140430680{void* game;D2ActiveRoomStrc* room;void* owner;int id,enabled,zero,x,y,value;unsigned short flags;unsigned short unknown;unsigned unknown2;void* extra;};
void* sub_000000014042FF30(SpawnArgs_140430680*); // 0x000000014042FF30
// 0x0000000140430750
void* sub_0000000140430750(void* game,void* owner,D2UnitStrc* unit,int id,int unused,int value,unsigned short flags){SpawnArgs_140430680 context;context.enabled=1;context.zero=0;context.id=id;context.extra=nullptr;context.room=UNITS_GetRoom(unit);context.value=value;context.flags=flags;context.game=game;context.owner=owner;context.x=X(unit);context.y=Y(unit);return sub_000000014042FF30(&context);}
