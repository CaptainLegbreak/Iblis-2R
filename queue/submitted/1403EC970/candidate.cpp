// ArcanePortal modern58EFA0 plus primaryObjMode3268 and actual a2q4.cpp1211 SetPortalMode.
#include "D2Assert.h"
struct Quest{int id;char u4[0x62];unsigned short sanctuary,cellar;char u6A[0x2A6];Quest* prev;};
struct Control{Quest* last;};
struct Game{char u0[0x106];unsigned char version;char u107[0x69];unsigned frame;char u174[0x2064];Control* quests;};
struct Unit{int type;unsigned cls;int id;unsigned mode;};
struct Level{char u0[0x1F8];int id;};
struct DrlgRoom{char u0[0x90];Level* level;};
struct Room{char u0[0x18];DrlgRoom* drlg;};
struct Op{Game* game;Unit* object;Unit* player;void* seed;int index;};
struct D2TxtRecord_000000014029C050{char u0[0x98];unsigned frames[8];char uB8[0xB0];};
Room* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs Room/Unit are established D2ActiveRoomStrc/D2UnitStrc prefixes, local names only; pointer ABI unchanged.
void UNITS_ChangeAnimMode(Unit*,int); // 0x000000014027F320
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
void sub_0000000140338100(Game*,Unit*,int,int); // 0x0000000140338100
// iblis: differs Unit is the same D2UnitStrc live prefix; pointer ABI unchanged.
inline unsigned Mode(Unit*u){if(!u)return 0;return u->mode;}
inline int LevelId(Room*r){if(!r)return 0;return r->drlg->level->id;}
inline Quest* FindQuest(Game*g,int id){auto c=g->quests;if(c){for(auto q=c->last;q;q=q->prev)if(q->id==id)return q;}return nullptr;}
inline void SetPortalMode(Game*g,int id){auto q=FindQuest(g,11);if(!q)return;if(id==74){if(!q->cellar){q->cellar=1;q->sanctuary=2;}}else if(id==54){if(!q->sanctuary){q->sanctuary=1;q->cellar=2;}}}
// 0x00000001403EC970
int sub_00000001403EC970(Op*op){
 if(Mode(op->object)!=0 && Mode(op->object)!=2)return 0;
 int level=LevelId(UNITS_GetRoom(op->object));if(level!=54 && level!=74)return 0;
 if(Mode(op->object)==0){UNITS_ChangeAnimMode(op->object,1);auto r=sub_000000014029C050(op->game->version,op->index);Event(op->game,op->object,1,(r->frames[1]>>8)+op->game->frame+1,nullptr,0,0,0);return 1;}
 if(level==54)sub_0000000140338100(op->game,op->player,74,11);else sub_0000000140338100(op->game,op->player,54,0);
 SetPortalMode(op->game,level);return 1;
}
