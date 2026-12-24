#include "D2Assert.h"
struct D2GameStrc;struct D2UnitStrc;
struct Level{char p[0x1F8];int id;};
struct RoomEx{char p[0x50];unsigned flags;char p2[0x3C];Level* level;};
struct D2ActiveRoomStrc{char p[0x18];RoomEx* ex;};
struct Data{char p[9];unsigned char portal;};
struct D2UnitStrc{int type;char p[0xC];Data* data;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
// Complete Codex Skills.cpp2857 has five formals; second unit is genuinely unused in its full body, retained here.
D2UnitStrc* sub_00000001403683C0(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,int); // 0x00000001403683C0
inline int LevelId(D2ActiveRoomStrc* r){return r?r->ex->level->id:0;}
inline unsigned char Portal(D2UnitStrc* u){D2_ASSERT(u);D2_ASSERT(u->type==2);return u->data->portal;}
inline void Portal(D2UnitStrc* u,unsigned char flags){D2_ASSERT(u);D2_ASSERT(u->type==2);u->data->portal=flags;}
inline void Toggle(D2ActiveRoomStrc* r){if(r)r->ex->flags|=0x400000;}
// Full D2MOO ObjMode.cpp CreateOutdoorHellPortal; current Codex five-formal portal ABI retained.
// 0x000000014038D100
void sub_000000014038D100(D2GameStrc* game,D2UnitStrc* object){
 int source=LevelId(UNITS_GetRoom(object));
 int destination=127;
 if(source==111)destination=125;else if(source==112)destination=126;
 auto other=sub_00000001403683C0(game,object,object,destination,source);
 if(other)Portal(other,Portal(other)|3);
 Toggle(UNITS_GetRoom(object));Toggle(UNITS_GetRoom(other));
}
