// Complete modern93847 object source; room/unit fields copied from established gameplay layouts.
#include "D2Assert.h"
struct Game{char u0[0x106];unsigned char version;char u107[0x69];unsigned frame;};
struct Room;
struct Path{char u0[0x20];Room* room;};
struct Unit{int type;unsigned cls;int id;unsigned mode;char u10[0x28];Path* path;char u40[0x120];Unit* next;};
struct Room{Room** nearRooms;char u8[0x38];unsigned nNear;char u44[0x64];Unit* first;};
struct Op{Game* game;Unit* object;Unit* player;void* seed;int index;};
struct D2TxtRecord_000000014029C050{char u0[0x98];unsigned frames[8];char uB8[0xB0];};
Room* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs Room/Unit are the same established D2ActiveRoomStrc/D2UnitStrc live prefixes, local names only; pointer ABI unchanged.
void UNITS_ChangeAnimMode(Unit*,int); // 0x000000014027F320
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
void sub_0000000140376200(Game*,Unit*,Unit*); // 0x0000000140376200
// iblis: differs Unit is the same D2UnitStrc live prefix used by canonical warp declaration; pointer ABI unchanged.
inline unsigned Mode(Unit*u){if(!u)return 0;return u->mode;}
inline Unit* First(Room*r){D2_ASSERT(r);return r->first;}
inline int Type(Unit*u){D2_ASSERT(u);return u->type;}
// Real Units.cpp room accessor body at observed inner-loop inline sites; outer calls stay canonical.
inline Room* InnerRoom(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return *(Room**)u->path;default:if(u->path)return u->path->room;return nullptr;}}
inline void Adjacent(Room*r,Room*** out,int*n){D2_ASSERT(r);*out=r->nearRooms;*n=r->nNear;}
// Full modern unpaired140590160, primary ObjMode.cpp47.
// 0x00000001403E6BC0
int sub_00000001403E6BC0(Op* op){
 if(Mode(op->object)!=0 && Mode(op->object)!=2)return 0;
 if(Mode(op->object)==0){UNITS_ChangeAnimMode(op->object,1);auto r=sub_000000014029C050(op->game->version,op->index);Event(op->game,op->object,1,op->game->frame+(r->frames[1]>>8)+1,nullptr,0,0,0);return 1;}
 Room** rooms=nullptr;int n=0;Room* room=UNITS_GetRoom(op->object);Adjacent(room,&rooms,&n);
 Unit* tile=nullptr;
 for(unsigned i=0;i<(unsigned)n && !(tile && UNITS_GetRoom(tile)==room);++i){
  for(Unit*u=First(rooms[i]);u && !(tile && InnerRoom(tile)==room);u=u->next){if(Type(u)==5)tile=u;}
 }
 if(tile)sub_0000000140376200(op->game,op->player,tile);
 return tile!=nullptr;
}
