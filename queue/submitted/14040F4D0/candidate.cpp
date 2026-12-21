#include "D2Assert.h"
struct Unit{unsigned type;int classId,id;unsigned mode;};struct Quest;struct Room;
struct Control{Quest*first;};struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;char gap174[0x2064];Control*control;};
struct Op{Game*game;Unit*object;Room*room;};
struct Quest{int id,pad4;Game*game;char gap10[0x56];unsigned short sanctuary,cellar;char gap6A[0x2a6];Quest*next;};
struct Level{char gap[0x1f8];int id;};struct RoomEx{char gap[0x90];Level*level;};struct Room{char gap[0x18];RoomEx*ex;};
struct D2TxtRecord_000000014029C050{char gap[0x98];unsigned frames[8];char gapB8[0xb0];};
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs equivalent actual game/unit prefixes, complete canonical eight-slot event scheduler.
__forceinline Quest* GetQuest(Game*g,int id){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
void UNITS_ChangeAnimMode(Unit*,int); // 0x000000014027F320
// iblis: differs equivalent actual Unit prefix, complete two-slot gameplay mode setter.
__forceinline int LevelId(Room*r){if(!r)return 0;return r->ex->level->id;}
__forceinline int ClassId(Unit*u){if(!u)return -1;return u->classId;}
// Full supportedunpaired5A0550 +primarya2q4.cpp1174, canonical actual modern8formals retained.
// 0x000000014040F4D0
void OBJECTS_InitFunction29_ArcaneSanctuaryPortal(Op*op){auto q=GetQuest(op->game,11);if(!q)return;int level=LevelId(op->room);if(level==74){UNITS_ChangeAnimMode(op->object,q->sanctuary);if(q->sanctuary==1){q->sanctuary=2;auto row=sub_000000014029C050(op->game->version,ClassId(op->object));Event(op->game,op->object,1,(row->frames[1]>>8)+op->game->frame+1,nullptr,0,0,0);}}else if(level==54){UNITS_ChangeAnimMode(op->object,q->cellar);if(q->cellar==1){q->cellar=2;auto row=sub_000000014029C050(op->game->version,ClassId(op->object));Event(op->game,op->object,1,(row->frames[1]>>8)+op->game->frame+1,nullptr,0,0,0);}}}
