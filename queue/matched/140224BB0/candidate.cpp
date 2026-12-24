#include "D2Assert.h"
// Non-original partial dynamic path prefix with observed old/new movement values.
struct Path{char pad[0x58];int previous,current;};struct D2UnitStrc{int dwUnitType;char pad[0x34];Path* path;};struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
void sub_0000000140223CB0(D2UnitStrc*,int); // 0x0000000140223CB0
// iblis: differs the same object under the type this unit uses
int sub_0000000140224A70(D2UnitStrc*,int); // 0x0000000140224A70
void sub_0000000140223A00(D2UnitStrc*); // 0x0000000140223A00
__forceinline void Set(D2UnitStrc* unit,int value){D2_ASSERT(unit->dwUnitType!=5);unit->path->current=value;}
// 0x0000000140224BB0
void sub_0000000140224BB0(D2UnitStrc* unit){D2_ASSERT(unit);D2_ASSERT(unit->dwUnitType!=5);auto path=unit->path;if(path){if(UNITS_GetRoom(unit)){sub_0000000140223CB0(unit,1);Set(unit,sub_0000000140224A70(unit,path->previous));sub_0000000140223A00(unit);}else{Set(unit,sub_0000000140224A70(unit,path->previous));}}}
