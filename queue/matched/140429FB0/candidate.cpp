// Source-anchored ordinary quest/object initialization, current inline quest lookup.
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct D2UnitStrc{int type;unsigned cls;int id;unsigned mode;char u10[0x114];unsigned flags;};
struct Game;struct Quest{int id;int unknown4;Game*game;char u10[0x300];Quest*prev;};
struct Control{Quest*last;};struct Game{char u0[0x170];unsigned frame;char u174[0x2064];Control*control;};
struct Seed{unsigned low,high;};
struct Init{Game*game;D2UnitStrc*object;D2ActiveRoomStrc*room;Seed*seed;char u20[8];int x,y;};
void sub_000000014027F320(D2UnitStrc*,int); // 0x000000014027F320
// iblis: differs same established Unit liveprefix named D2UnitStrc; physicalpointer ABI unchanged.
inline Quest* FindQuest(Game*g,int id){auto c=g->control;if(c)for(auto q=c->last;q;q=q->prev)if(q->id==id)return q;return nullptr;}
inline unsigned Mode(D2UnitStrc*u){if(!u)return 0;return u->mode;}
struct CountessData{char u20[0x68];int guids[8];unsigned short count;char uAA[0x8E];unsigned char killed,deathMissiles;};struct CountessQuest{int id;int unknown4;Game*game;char u10[0x10];CountessData d;};
void sub_00000001404295F0(Quest*,void*); // 0x00000001404295F0
void sub_0000000140336310(Game*,D2UnitStrc*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs same canonical Unit prefix named D2UnitStrc; physicalpointerABI/full8args unchanged.
// 0x0000000140429FB0
void sub_0000000140429FB0(Init*op){
 auto q=(CountessQuest*)FindQuest(op->game,5);if(!q)return;
 CountessData*data=&q->d;int id=!op->object ? -1 : op->object->id;
 for(int i=0;i<data->count;++i)if(data->guids[i]==id)return;
 if(data->count<8){data->guids[data->count]=id;++data->count;}
 sub_00000001404295F0((Quest*)q,data);
 if(data->killed && !data->deathMissiles)sub_0000000140336310(q->game,op->object,7,q->game->frame+10,nullptr,0,0,0);
}
