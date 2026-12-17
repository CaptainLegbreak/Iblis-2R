#include "D2Assert.h"
// Non-original minimal room/level prefixes; unused coordinate outputs are ordinary locals.
struct Level{char pad[0x1f8];int id;};struct RoomEx{char pad[0x90];Level* level;};struct Room{char pad[0x18];RoomEx* roomEx;};struct Act{char pad[0x18];void* rooms;};
Room* sub_00000001402E5B40(void*,void*,int,int*,int*); // 0x00000001402E5B40
// 0x000000014023CA70
int sub_000000014023CA70(void* context,Act* act,int id){if(!act)return 0;int y,x;auto room=sub_00000001402E5B40(context,act->rooms,id,&x,&y);D2_ASSERT(room);auto roomEx=room->roomEx;D2_ASSERT(roomEx);auto level=roomEx->level;D2_ASSERT(level);return level->id;}
