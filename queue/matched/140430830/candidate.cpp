#include "D2Assert.h"
// Non-original partial active-room, generation flags and level prefixes.
struct D2UnitStrc;struct D2GameStrc{char pad[0x106];unsigned char version;};struct Level{char p[0x1f8];int id;};struct RoomEx{char p[0x50];unsigned flags;char p2[0x3c];Level* level;};struct D2ActiveRoomStrc{char p[0x18];RoomEx* roomEx;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
short sub_00000001402991F0(unsigned char,D2ActiveRoomStrc*,int); // 0x00000001402991F0
void* sub_0000000140430680(D2GameStrc*,D2UnitStrc*,int,int,int,short); // 0x0000000140430680
// 0x0000000140430830
void* sub_0000000140430830(D2GameStrc* game,D2UnitStrc* unit,int id,int flag,int value){auto room=UNITS_GetRoom(unit);if(!room)return nullptr;auto roomEx=room->roomEx;D2_ASSERT(roomEx);if((roomEx->flags&0x800000)||!roomEx->level->id)return nullptr;short adjusted=sub_00000001402991F0(game->version,room,id);return sub_0000000140430680(game,unit,adjusted,flag,value,0);}
