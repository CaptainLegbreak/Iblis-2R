#include "D2Assert.h"
struct D2UnitStrc;
struct D2ActiveRoomStrc {char pad[0x30];D2UnitStrc* first;};
struct D2UnitStrc {char pad[0x150];D2UnitStrc* next;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
// From Iblis-Codex UNITROOM_RemoveUnitFromUpdateQueue0064C1B0; real room update-list getter is inlined as first at30.
// 0x0000000140262880
void UNITROOM_RemoveUnitFromUpdateQueue(D2UnitStrc* unit){D2_ASSERT(unit);auto room=UNITS_GetRoom(unit);if(!room){D2_ASSERT(!unit->next);return;}auto first=&room->first;auto current=*first;D2UnitStrc* previous=nullptr;for(;current;current=current->next){if(current==unit)break;previous=current;}if(current){if(!previous){*first=current->next;}else{previous->next=current->next;}current->next=nullptr;}}
