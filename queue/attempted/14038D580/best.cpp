#include <cstring>
struct D2UnitStrc;
struct D2GameStrc;
struct Level{char pad[0x1f8];int id;};
struct RoomData{char pad[0x90];Level* level;};
struct D2ActiveRoomStrc{char pad[0x18];RoomData* data;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
unsigned char sub_0000000140236B10(D2UnitStrc*); // 0x140236B10
// iblis: differs Opaque shared unit name view; actual source uses D2UnitStrc_140236B10 prefix.
int sub_000000014038EF40(D2GameStrc*,D2UnitStrc*); // 0x14038EF40
extern int(*const g_00000001415737A0[])(D2GameStrc*,D2UnitStrc*); // 0x1415737A0
// 0x14038D580
void sub_000000014038D580(D2GameStrc* game,D2UnitStrc* unit){auto room=UNITS_GetRoom(unit);int level=room?room->data->level->id:0;unsigned char type=sub_0000000140236B10(unit)&0x7f;if(type>=10)return;unsigned char eight=8,three=3;
// non-original: representation comparisons retain the generic dispatch-table index across the special cases.
if(!memcmp(&type,&eight,1)){if(level>=75)sub_000000014038EF40(game,unit);else g_00000001415737A0[type](game,unit);return;}if(!memcmp(&type,&three,1)){if(level>=40||level==25)g_00000001415737A0[type](game,unit);else sub_000000014038EF40(game,unit);return;}if((type==1||type==4)&&level<40)sub_000000014038EF40(game,unit);else g_00000001415737A0[type](game,unit);}
