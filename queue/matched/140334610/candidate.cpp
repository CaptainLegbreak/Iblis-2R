#include "D2Assert.h"
struct Level {char pad00[0x1f8];int id;};
struct RoomEx {char pad00[0x90];Level* level;};
struct D2ActiveRoomStrc {char pad00[0x18];RoomEx* roomEx;};
struct Holder {char pad00[0x18];void* current;};
struct Unit {char pad00[0x100];Holder* holder;char pad108[0x24];int ownerId;};
struct Game;struct Game_14032D230;
D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs Same unit as D2UnitStrc, using the holder-field view needed by this wrapper.
void sub_000000014032D9E0(Game*,Unit*); // 0x000000014032D9E0
void sub_000000014032D230(Game_14032D230*,Unit*,int); // 0x000000014032D230
inline void ClearCurrent(Unit* unit){D2_ASSERT(unit);if(unit->holder)unit->holder->current=nullptr;unit->ownerId=-1;}
// Chooses town mode5 or outside mode1, preserves requested mode without a room, then clears current action.
// 0x0000000140334610
void sub_0000000140334610(Game* game,Unit* unit,int mode){auto room=UNITS_GetRoom(unit);if(room){switch(room->roomEx->level->id){case 1:case 40:case 75:case 103:case 109:mode=5;break;default:mode=1;break;}}sub_000000014032D9E0(game,unit);sub_000000014032D230(reinterpret_cast<Game_14032D230*>(game),unit,mode);ClearCurrent(unit);}
