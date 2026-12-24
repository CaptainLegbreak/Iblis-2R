#include "D2Assert.h"
// Non-original minimal room/level prefixes; unused coordinate outputs are ordinary locals.
struct Level{char pad[0x1f8];int id;};struct RoomEx{char pad[0x90];Level* level;};struct Room{char pad[0x18];RoomEx* roomEx;};struct Act{char pad[0x18];void* rooms;};
Room* sub_000000014029DD30(void*,void*,int,int*,int*); // 0x000000014029DD30
// 0x00000001401F7900
int sub_00000001401F7900(void* context,Act* act,int id){if(!act)return 0;int y,x;auto room=sub_000000014029DD30(context,act->rooms,id,&x,&y);D2_ASSERT(room);auto roomEx=room->roomEx;D2_ASSERT(roomEx);auto level=roomEx->level;D2_ASSERT(level);return level->id;}
