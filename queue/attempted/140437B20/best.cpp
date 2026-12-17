#include "D2Assert.h"
struct D2UnitStrc{int type,classId,id,mode;char pad[0xA2];unsigned short skill;char pad2[4];D2UnitStrc* owner;char pad3[0x64];unsigned dwFlagEx;};
struct Event{char pad[0x10];D2UnitStrc* object;D2UnitStrc* unit;};
struct State{char pad[0x2c];unsigned char active;char pad2[3];int id;};
void sub_00000001402AA2B0(D2UnitStrc*); // 0x1402AA2B0
// 0x140437B20
void sub_0000000140437B20(State* state,Event* event){
 int fallback=-1;int classId=fallback;if(event->object)classId=event->object->classId;
 if((unsigned short)classId==254&&state->active==1){
 D2UnitStrc* unit=event->unit;
 int id=fallback;if(unit)id=unit->id;
 if(id==state->id){D2_ASSERT(unit);if(unit->classId!=5&&unit->classId!=6){unit->owner=unit;unit->skill=74;sub_00000001402AA2B0(unit);unit->dwFlagEx|=0x400;}state->active=0;}}
}
