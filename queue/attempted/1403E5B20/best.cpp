#include <cstring>
struct D2UnitStrc;
struct D2GameStrc;
struct Level{char pad[0x1f8];int id;};
struct RoomData{char pad[0x90];Level* level;};
struct D2ActiveRoomStrc{char pad[0x18];RoomData* data;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
unsigned char sub_000000014027D9A0(D2UnitStrc*); // 0x14027D9A0
// iblis: differs Opaque shared unit name view; actual source uses D2UnitStrc_14027D9A0 prefix.
int sub_00000001403E74E0(D2GameStrc*,D2UnitStrc*); // 0x1403E74E0
extern int(*const g_000000014164D7B0[])(D2GameStrc*,D2UnitStrc*); // 0x14164D7B0
// 0x1403E5B20
void sub_00000001403E5B20(D2GameStrc* game,D2UnitStrc* unit){auto room=UNITS_GetRoom(unit);int level=room?room->data->level->id:0;unsigned char type=sub_000000014027D9A0(unit)&0x7f;if(type>=10)return;unsigned char eight=8,three=3;
// non-original: representation comparisons retain the generic dispatch-table index across the special cases.
if(!memcmp(&type,&eight,1)){if(level>=75)sub_00000001403E74E0(game,unit);else g_000000014164D7B0[type](game,unit);return;}if(!memcmp(&type,&three,1)){if(level>=40||level==25)g_000000014164D7B0[type](game,unit);else sub_00000001403E74E0(game,unit);return;}if((type==1||type==4)&&level<40)sub_00000001403E74E0(game,unit);else g_000000014164D7B0[type](game,unit);}
