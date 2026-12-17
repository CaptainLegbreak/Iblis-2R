#include "D2Assert.h"
struct D2UnitStrc;
struct Level{char pad[0x1f8];int id;};struct RoomEx{char pad[0x90];Level*level;};struct D2ActiveRoomStrc{char pad[0x18];RoomEx*extended;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
inline int LevelId(D2ActiveRoomStrc*r){int id=0;if(r)id=r->extended->level->id;return id;}
struct D2UnitStrc{char pad[0x28];unsigned seedLow,seedHigh;};
struct Quest{char pad[0x2e0];int value;};struct D2GameStrc{char pad[0x1d0];Quest*quests[1];};
inline unsigned Roll(D2UnitStrc*u){D2_ASSERT(u);unsigned long long value=static_cast<unsigned long long>(u->seedLow)*0x6ac690c5+u->seedHigh;u->seedLow=static_cast<unsigned>(value);u->seedHigh=static_cast<unsigned>(value>>32);return static_cast<unsigned>(value);}
// 0x00000001404A9670
int sub_00000001404A9670(D2GameStrc*game,D2UnitStrc*unit){int id=LevelId(UNITS_GetRoom(unit));auto q=game->quests[id];int value=q->value;if(value<0){if(id<40){q->value=0;return 0;}value=Roll(unit)%3;q->value=value;}return value;}
