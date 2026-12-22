#include "D2Assert.h"
// Non-original partial dynamic path prefix with observed old/new movement values.
struct Path{char pad[0x58];int previous,current;};struct D2UnitStrc{int dwUnitType;char pad[0x34];Path* path;};struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
void sub_000000014026AB30(D2UnitStrc*,int); // 0x000000014026AB30
// iblis: differs the same object under the type this unit uses
int sub_000000014026B8F0(D2UnitStrc*,int); // 0x000000014026B8F0
void sub_000000014026A880(D2UnitStrc*); // 0x000000014026A880
__forceinline void Set(D2UnitStrc* unit,int value){D2_ASSERT(unit->dwUnitType!=5);unit->path->current=value;}
// 0x000000014026BA30
void sub_000000014026BA30(D2UnitStrc* unit){D2_ASSERT(unit);D2_ASSERT(unit->dwUnitType!=5);auto path=unit->path;if(path){if(UNITS_GetRoom(unit)){sub_000000014026AB30(unit,1);Set(unit,sub_000000014026B8F0(unit,path->previous));sub_000000014026A880(unit);}else{Set(unit,sub_000000014026B8F0(unit,path->previous));}}}
