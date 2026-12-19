#include "D2Assert.h"
struct Level {char pad00[0x1f8];int id;};
struct RoomEx {char pad00[0x90];Level* level;};
struct D2ActiveRoomStrc {char pad00[0x18];RoomEx* roomEx;};
struct Holder {char pad00[0x18];void* current;};
struct Unit {char pad00[0x100];Holder* holder;char pad108[0x24];int ownerId;};
struct Game;struct Game_140378920;
D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs Same unit as D2UnitStrc, using the holder-field view needed by this wrapper.
void sub_00000001403790D0(Game*,Unit*); // 0x00000001403790D0
void sub_0000000140378920(Game_140378920*,Unit*,int); // 0x0000000140378920
inline void ClearCurrent(Unit* unit){D2_ASSERT(unit);if(unit->holder)unit->holder->current=nullptr;unit->ownerId=-1;}
// Chooses town mode5 or outside mode1, preserves requested mode without a room, then clears current action.
// 0x000000014037FE90
void sub_000000014037FE90(Game* game,Unit* unit,int mode){auto room=UNITS_GetRoom(unit);if(room){switch(room->roomEx->level->id){case 1:case 40:case 75:case 103:case 109:mode=5;break;default:mode=1;break;}}sub_00000001403790D0(game,unit);sub_0000000140378920(reinterpret_cast<Game_140378920*>(game),unit,mode);ClearCurrent(unit);}
