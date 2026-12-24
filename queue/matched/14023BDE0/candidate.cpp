#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;char prePath[0x30];void* path;char pad[0x138];int cachedType;unsigned cachedKind;int width,height;};
int sub_0000000140237600(D2UnitStrc*); // 0x140237600
int sub_00000001402376B0(D2UnitStrc*); // 0x1402376B0
// non-original: reconstructed cached-size accessors from the observed shared refresh condition and field stores.
inline void Update(D2UnitStrc* unit){if(unit->cachedType!=unit->dwUnitType||unit->cachedKind!=unit->dwClassId){unit->cachedType=unit->dwUnitType;unit->cachedKind=unit->dwClassId;unit->width=sub_0000000140237600(unit);unit->height=sub_00000001402376B0(unit);}}
inline int Width(D2UnitStrc* unit){D2_ASSERT(unit);Update(unit);return unit->width;}

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
int sub_000000014023BD00(int,int,int,int,int,int,D2ActiveRoomStrc*,int); // 0x000000014023BD00
inline int X(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x10);default:if(unit->path)return *(unsigned short*)((char*)unit->path+2);return 0;}}
inline int Y(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x14);default:if(unit->path)return *(unsigned short*)((char*)unit->path+6);return 0;}}
// 0x000000014023BDE0
int sub_000000014023BDE0(D2UnitStrc* unit,int a,int b,int c){if(!unit)return 0;auto room=UNITS_GetRoom(unit);if(!room)return 0;int x=X(unit),y=Y(unit);return sub_000000014023BD00(x,y,Width(unit),a,b,2,room,c);}
