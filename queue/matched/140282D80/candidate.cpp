#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;char prePath[0x30];void* path;char pad[0x138];int cachedType;unsigned cachedKind;int width,height;};
int sub_000000014027E550(D2UnitStrc*); // 0x14027E550
int sub_000000014027E600(D2UnitStrc*); // 0x14027E600
// non-original: reconstructed cached-size accessors from the observed shared refresh condition and field stores.
inline void Update(D2UnitStrc* unit){if(unit->cachedType!=unit->dwUnitType||unit->cachedKind!=unit->dwClassId){unit->cachedType=unit->dwUnitType;unit->cachedKind=unit->dwClassId;unit->width=sub_000000014027E550(unit);unit->height=sub_000000014027E600(unit);}}
inline int Width(D2UnitStrc* unit){D2_ASSERT(unit);Update(unit);return unit->width;}

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
int sub_0000000140282CA0(int,int,int,int,int,int,D2ActiveRoomStrc*,int); // 0x0000000140282CA0
inline int X(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x10);default:if(unit->path)return *(unsigned short*)((char*)unit->path+2);return 0;}}
inline int Y(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x14);default:if(unit->path)return *(unsigned short*)((char*)unit->path+6);return 0;}}
// 0x0000000140282D80
int sub_0000000140282D80(D2UnitStrc* unit,int a,int b,int c){if(!unit)return 0;auto room=UNITS_GetRoom(unit);if(!room)return 0;int x=X(unit),y=Y(unit);return sub_0000000140282CA0(x,y,Width(unit),a,b,2,room,c);}
