#include "D2Assert.h"
struct D2UnitStrc;
struct D2ActiveRoomStrc {char pad[0x30];D2UnitStrc* first;};
struct D2UnitStrc {char pad[0x150];D2UnitStrc* next;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
// From Iblis-Codex UNITROOM_RemoveUnitFromUpdateQueue0064C1B0; real room update-list getter is inlined as first at30.
// 0x00000001402AA5F0
void sub_00000001402AA5F0(D2UnitStrc* unit){D2_ASSERT(unit);auto room=UNITS_GetRoom(unit);if(!room){D2_ASSERT(!unit->next);return;}auto first=&room->first;auto current=*first;D2UnitStrc* previous=nullptr;for(;current;current=current->next){if(current==unit)break;previous=current;}if(current){if(!previous){*first=current->next;current->next=nullptr;}else{previous->next=current->next;current->next=nullptr;}}}
