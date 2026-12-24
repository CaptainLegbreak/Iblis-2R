#include "D2Assert.h"
struct Game{char p[0x106];unsigned char version;char p2[0x69];unsigned frame;};
struct Level{char p[0x1F8];int id;};struct RoomEx{char p[0x50];unsigned flags;char p2[0x3C];Level* level;};struct D2ActiveRoomStrc{char p[0x18];RoomEx* roomEx;};
struct ObjectData{char p[9];unsigned char flags;};struct Unit{int type,cls;char p8[8];ObjectData* data;char p18[0x9A];unsigned short sound;char pB4[4];Unit* soundTarget;char pC0[0x64];unsigned flags;};
struct Coord{int x,y;};struct D2TxtRecord_0000000140254330{char p[0x9C];unsigned delay;};
unsigned char sub_0000000140212520(unsigned char,int); // 0x0000000140212520
void sub_0000000140262540(Unit*); // 0x0000000140262540
D2ActiveRoomStrc* sub_0000000140265040(D2ActiveRoomStrc*,Coord*,Coord*,int,int,int,int,int,int); // 0x0000000140265040
D2ActiveRoomStrc* sub_0000000140255D60(D2ActiveRoomStrc*,int,int); // 0x0000000140255D60
Unit* sub_000000014032B170(int,int,int,int,Game*,D2ActiveRoomStrc*,unsigned short,int,int,void*); // 0x000000014032B170
void sub_0000000140238380(Unit*,int); // 0x0000000140238380
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char,unsigned); // 0x0000000140254330
void EVENT_SetEvent(Game*,Unit*,int,unsigned,int,int,int); // 0x00000001402EC310
Unit* sub_00000001403683C0(Game*,Unit*,Unit*,int,int); // 0x00000001403683C0
D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
inline int LevelId(D2ActiveRoomStrc* r){return r->roomEx->level->id;}
inline bool Town(D2ActiveRoomStrc* room){switch(LevelId(room)){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
// Source: permitted93847unpaired432CE0 CreatePortal and D2MOO Skills.cpp3135. Minimal typedgameplay views; twin-link helper opaque, all actual callslots retained.
// 0x0000000140368700
int sub_0000000140368700(Game* game,Unit* owner,D2ActiveRoomStrc* room,int x,int y,int destination,Unit** out,int object,int permanent,int bypass){D2_ASSERT(game);D2_ASSERT(room);if(out)*out=nullptr;if(!bypass&&owner&&Town(room)){if((destination!=39&&(destination<133||destination>137))||object!=60){owner->soundTarget=owner;owner->sound=25;sub_0000000140262540(owner);owner->flags|=0x400;return 0;}}auto act=sub_0000000140212520(game->version,destination);int source=LevelId(room);if(act!=sub_0000000140212520(game->version,source))return 0;Coord pos{x,y};if(!permanent&&!sub_0000000140265040(room,&pos,&pos,3,0x3E01,0xC01,0,50,1))return 0;int targetX=pos.x,targetY=pos.y;auto targetRoom=sub_0000000140255D60(room,targetX,targetY);if(!targetRoom)return 0;auto portal=sub_000000014032B170(2,object,targetX,targetY,game,targetRoom,1,1,0,nullptr);if(out)*out=portal;sub_0000000140238380(portal,1);unsigned id=~0u;if(portal)id=portal->cls;auto record=sub_0000000140254330(game->version,id);EVENT_SetEvent(game,portal,1,game->frame+1+(record->delay>>8),0,0,0);auto link=sub_00000001403683C0(game,owner,portal,destination,source);if(!link)return 0;D2_ASSERT(link->type==2);link->data->flags|=3;targetRoom->roomEx->flags|=0x400000;auto other=UNITS_GetRoom(link);if(other)other->roomEx->flags|=0x400000;return 1;}

