#include "D2Assert.h"
// Complete primary a3q7/a3q1 object initialization; source-anchored init table141647EF0.
struct Unit;struct Room;struct Quest;struct Bits{unsigned char*data;};struct Control{Quest*first;int unknown,picked;Bits*flags;};struct Game{char gap[0x21d8];Control*control;};
struct Unit{int type,index,id,mode;void*data;char gap18[0x10c];unsigned flags;char gap128[0x30];Unit*next;};
struct Op{Game*game;Unit*object;Room*room;char gap18[0x10];int x,y;};
struct SpawnArgs_140430680{Game*game;Room*room;void*owner;int id,enabled,zero,x,y,value;short flags;void*extra;};
Unit* Spawn(SpawnArgs_140430680*); // 0x000000014042FF30
// iblis: differs same source-proven spawn payload and pointer-prefix result as canonical void* API.
inline Unit* SpawnMonster(Game*g,Room*r,int x,int y,int id,int mode,int value,short flags){SpawnArgs_140430680 p;p.enabled=mode;p.zero=0;p.id=id;p.extra=nullptr;p.room=r;p.value=value;p.flags=flags;p.game=g;p.owner=nullptr;p.x=x;p.y=y;return Spawn(&p);}
struct Ex{unsigned char startCreated,endCreated,endInitialized,startPresent;int x,y,id;unsigned char mapChanged;char gap11[0xf];void*map;};struct Quest{int id;char gap4[0x1c];Ex ex;char tail[0x2c8];Quest*next;};
inline Quest* GetQuest(Game*g,int id){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
int Flag(Bits*,int,int); // 0x00000001402CA820
// iblis: differs equivalent quest-bitbuffer prefix.
inline int Global(Game*g,int id,int state){D2_ASSERT(g->control->picked);return Flag(g->control->flags,id,state);}
Unit** Hash(int,Game*,unsigned); // 0x0000000140377260
// iblis: differs same gameplay hash bucket pointer prefix.
inline Unit* Server(Game*g,int type,int id){D2_ASSERT(g);auto bucket=Hash(type,g,id);if(!bucket)return nullptr;for(auto u=*bucket;u;u=u->next)if(u->id==id)return u;return nullptr;}
// 0x0000000140437150
void OBJECTS_InitFunction49_HratliStart(Op*p){auto q=GetQuest(p->game,14);if(!q||Global(p->game,16,13))return;auto ex=&q->ex;if(ex->startCreated&&Server(p->game,1,ex->id))return;auto unit=SpawnMonster(p->game,p->room,p->x,p->y,253,1,-1,0);if(unit){ex->id=unit->id;ex->startCreated=1;}}
