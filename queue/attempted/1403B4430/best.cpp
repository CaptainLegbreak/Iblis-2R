#include "D2Assert.h"
struct Game{char p[0x106];unsigned char version;char p2[0x69];unsigned frame;};
struct Level{char p[0x1F8];int id;};struct RoomEx{char p[0x50];unsigned flags;char p2[0x3C];Level* level;};struct D2ActiveRoomStrc{char p[0x18];RoomEx* roomEx;};
struct ObjectData{char p[9];unsigned char flags;};struct Unit{int type,cls;char p8[8];ObjectData* data;char p18[0x9A];unsigned short sound;char pB4[4];Unit* soundTarget;char pC0[0x64];unsigned flags;};
struct Coord{int x,y;};struct D2TxtRecord_000000014029C050{char p[0x9C];unsigned delay;};
unsigned char sub_00000001402593D0(unsigned char,int); // 0x00000001402593D0
void sub_00000001402AA2B0(Unit*); // 0x00000001402AA2B0
D2ActiveRoomStrc* sub_00000001402ACDB0(D2ActiveRoomStrc*,Coord*,Coord*,int,int,int,int,int,int); // 0x00000001402ACDB0
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
Unit* sub_00000001403767C0(int,int,int,int,Game*,D2ActiveRoomStrc*,unsigned short,int,int,void*); // 0x00000001403767C0
void sub_000000014027F320(Unit*,int); // 0x000000014027F320
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
void EVENT_SetEvent(Game*,Unit*,int,unsigned,int,int,int); // 0x0000000140336780
Unit* sub_00000001403B40F0(Game*,Unit*,Unit*,int,int); // 0x00000001403B40F0
D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
inline int LevelId(D2ActiveRoomStrc* r){return r->roomEx->level->id;}
inline bool Town(D2ActiveRoomStrc* room){switch(LevelId(room)){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
// Source: permitted93847unpaired432CE0 CreatePortal and D2MOO Skills.cpp3135. Minimal typedgameplay views; twin-link helper opaque, all actual callslots retained.
// 0x00000001403B4430
int sub_00000001403B4430(Game* game,Unit* owner,D2ActiveRoomStrc* room,int x,int y,int destination,Unit** out,int object,int permanent,int bypass){D2_ASSERT(game);D2_ASSERT(room);if(out)*out=nullptr;if(!bypass&&owner&&Town(room)){if((destination!=39&&(destination<133||destination>137))||object!=60){owner->soundTarget=owner;owner->sound=25;sub_00000001402AA2B0(owner);owner->flags|=0x400;return 0;}}auto act=sub_00000001402593D0(game->version,destination);int source=LevelId(room);if(act!=sub_00000001402593D0(game->version,source))return 0;Coord pos{x,y};if(!permanent&&!sub_00000001402ACDB0(room,&pos,&pos,3,0x3E01,0xC01,0,50,1))return 0;int targetX=pos.x,targetY=pos.y;auto targetRoom=sub_000000014029DA80(room,targetX,targetY);if(!targetRoom)return 0;auto portal=sub_00000001403767C0(2,object,targetX,targetY,game,targetRoom,1,1,0,nullptr);if(out)*out=portal;sub_000000014027F320(portal,1);unsigned id=~0u;if(portal)id=portal->cls;auto record=sub_000000014029C050(game->version,id);EVENT_SetEvent(game,portal,1,game->frame+1+(record->delay>>8),0,0,0);auto link=sub_00000001403B40F0(game,owner,portal,destination,source);if(!link)return 0;D2_ASSERT(link->type==2);link->data->flags|=3;targetRoom->roomEx->flags|=0x400000;auto other=UNITS_GetRoom(link);if(other)other->roomEx->flags|=0x400000;return 1;}

