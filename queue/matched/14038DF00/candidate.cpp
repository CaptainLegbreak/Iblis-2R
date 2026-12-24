// Complete modern93847 object source; room/unit fields copied from established gameplay layouts.
#include "D2Assert.h"
struct Game{char u0[0x106];unsigned char version;char u107[0x69];unsigned frame;};
struct Room;
struct Path{char u0[0x20];Room* room;};
struct Unit{int type;unsigned cls;int id;unsigned mode;char u10[0x28];Path* path;char u40[0x120];Unit* next;};
struct Room{Room** nearRooms;char u8[0x38];unsigned nNear;char u44[0x64];Unit* first;};
struct Op{Game* game;Unit* object;Unit* player;void* seed;int index;};
struct D2TxtRecord_0000000140254330{char u0[0x98];unsigned frames[8];char uB8[0xB0];};
Room* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs Room/Unit are the same established D2ActiveRoomStrc/D2UnitStrc live prefixes, local names only; pointer ABI unchanged.
void sub_000000014038DCF0(Unit*,Unit*,Room*); // 0x000000014038DCF0
inline unsigned Mode(Unit*u){if(!u)return 0;return u->mode;}
inline Unit* First(Room*r){D2_ASSERT(r);return r->first;}
inline int Type(Unit*u){D2_ASSERT(u);return u->type;}
// Real Units.cpp room accessor body at observed inner-loop inline sites; outer calls stay canonical.
inline Room* InnerRoom(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return *(Room**)u->path;default:if(u->path)return u->path->room;return nullptr;}}
inline void Adjacent(Room*r,Room*** out,int*n){D2_ASSERT(r);*out=r->nearRooms;*n=r->nNear;}
inline int Class(Unit*u){if(!u)return -1;return u->cls;}
// 0x000000014038DF00
int sub_000000014038DF00(Op* op){
 if(Mode(op->object)!=0)return 0;
 Room** rooms=nullptr;int n=0;Room* room=UNITS_GetRoom(op->object);Adjacent(room,&rooms,&n);Unit* target=nullptr;
 for(unsigned i=0;i<(unsigned)n;++i){
  if(target && UNITS_GetRoom(target)==room)break;
  for(Unit*u=First(rooms[i]);u;u=u->next){
   if(target && InnerRoom(target)==room)break;
   if(Type(u)==2 && u!=op->object && Class(u)==Class(op->object))target=u;
  }
 }
 if(!target)return 0;
 Room* dest=UNITS_GetRoom(target);sub_000000014038DCF0(op->player,target,dest);return 1;
}
