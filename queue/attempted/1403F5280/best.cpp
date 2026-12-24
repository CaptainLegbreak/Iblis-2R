#include "D2Assert.h"
// Complete primary a3q7/a3q1 object initialization; source-anchored init table141647EF0.
struct Unit;struct Room;struct Quest;struct Bits{unsigned char*data;};struct Control{Quest*first;int unknown,picked;Bits*flags;};struct Game{char gap[0x21d8];Control*control;};
struct Unit{int type,index,id,mode;void*data;char gap18[0x10c];unsigned flags;char gap128[0x30];Unit*next;};
struct Op{Game*game;Unit*object;Room*room;char gap18[0x10];int x,y;};
struct SpawnArgs_1403E4640{Game*game;Room*room;void*owner;int id,enabled,zero,x,y,value;short flags;unsigned short unknown;unsigned unknown2;void*extra=nullptr;};
Unit* Spawn(SpawnArgs_1403E4640*); // 0x00000001403E3D80
// iblis: differs same source-proven spawn payload and pointer-prefix result as canonical void* API.
inline Unit* SpawnMonster(Game*g,Room*r,int x,int y,int id,int mode,int value,short flags,int guid=0){SpawnArgs_1403E4640 p;p.zero=guid;p.id=id;p.enabled=mode;p.room=r;p.game=g;p.value=value;p.owner=nullptr;p.flags=flags;p.x=x;p.y=y;return Spawn(&p);}
struct Quest{int id;char gap4[0x3c];unsigned char spawned;char gap41[7];void*map;char gap50[4];int guid;unsigned char mapChanged;char gap59[0x2b7];Quest*next;};
inline Quest* GetQuest(Game*g,int id){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
int Flag(Bits*,int,int); // 0x0000000140281330
// iblis: differs equivalent quest-bitbuffer prefix.
inline int Global(Game*g,int id,int state){D2_ASSERT(g->control->picked);return Flag(g->control->flags,id,state);}
// Complete matched hash helper, private noinline; all own bytes independently checked.
static __declspec(noinline) Unit** Hash(int,Game*,unsigned);
// 0x000000014032BC10
static Unit** Hash(int type,Game*g,unsigned id){switch(type){case 0:return (Unit**)((char*)g+0x2230)+(id&127);case 1:return (Unit**)((char*)g+0x2630)+(id&127);case 2:return (Unit**)((char*)g+0x2A30)+(id&127);case 3:return (Unit**)((char*)g+0x3230)+(id&127);case 4:return (Unit**)((char*)g+0x2E30)+(id&127);}return nullptr;}
inline Unit* Server(Game*g,int type,int id){D2_ASSERT(g);auto bucket=Hash(type,g,id);if(!bucket)return nullptr;for(auto u=*bucket;u;u=u->next)if(u->id==id)return u;return nullptr;}
// MapAI member-transfer body: primary AiGeneral452 and Preset773; equivalent initialized prefixes.
inline void** MapAI(Unit*u){void*ai;if(u&&u->type==1&&u->data)ai=*(void**)((char*)u->data+0x38);else ai=nullptr;return(void**)((char*)ai+0x78);}
// 0x00000001403F5280
void OBJECTS_InitFunction52_NatalyaStart(Op*p){if(Global(p->game,22,13))return;auto q=GetQuest(p->game,20);if(q->spawned){auto unit=Server(p->game,1,q->guid);if(unit&&unit->index==297)return;}auto unit=SpawnMonster(p->game,p->room,p->x,p->y,297,1,-1,0);if(!unit)unit=SpawnMonster(p->game,p->room,p->x,p->y,297,1,3,0);if(!unit){q->spawned=0;return;}q->spawned=1;q->guid=!unit?-1:unit->id;if(unit&&q->map&&*(void**)((char*)q->map+8)&&!q->mapChanged){*MapAI(unit)=q->map;q->map=nullptr;q->mapChanged=1;}}
