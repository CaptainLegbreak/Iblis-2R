#include "D2Assert.h"
// Complete primary a3q7/a3q1 object initialization; source-anchored init table141647EF0.
struct Unit;struct Room;struct Quest;struct Bits{unsigned char*data;};struct Control{Quest*first;int unknown,picked;Bits*flags;};struct Game{char gap[0x21d8];Control*control;};
struct Unit{int type,index,id,mode;void*data;char gap18[0x10c];unsigned flags;char gap128[0x30];Unit*next;};
struct Op{Game*game;Unit*object;Room*room;char gap18[0x10];int x,y;};
struct SpawnArgs_1403E4640{Game*game;Room*room;void*owner;int id,enabled,zero,x,y,value;short flags;void*extra;};
Unit* Spawn(SpawnArgs_1403E4640*); // 0x00000001403E3D80
// iblis: differs same source-proven spawn payload and pointer-prefix result as canonical void* API.
inline Unit* SpawnMonster(Game*g,Room*r,int x,int y,int id,int mode,int value,short flags){SpawnArgs_1403E4640 p;p.enabled=mode;p.zero=0;p.id=id;p.extra=nullptr;p.room=r;p.value=value;p.flags=flags;p.game=g;p.owner=nullptr;p.x=x;p.y=y;return Spawn(&p);}
struct Ex{unsigned char startCreated,endCreated,endInitialized,startPresent;int x,y,id;unsigned char mapChanged;char gap11[0xf];void*map;};struct Quest{int id;char gap4[0x1c];Ex ex;char tail[0x2c8];Quest*next;};
inline Quest* GetQuest(Game*g,int id){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
int Flag(Bits*,int,int); // 0x0000000140281330
// iblis: differs equivalent quest-bitbuffer prefix.
inline int Global(Game*g,int id,int state){D2_ASSERT(g->control->picked);return Flag(g->control->flags,id,state);}
Unit** Hash(int,Game*,unsigned); // 0x000000014032BC10
// iblis: differs same gameplay hash bucket pointer prefix.
inline Unit* Server(Game*g,int type,int id){D2_ASSERT(g);auto bucket=Hash(type,g,id);if(!bucket)return nullptr;for(auto u=*bucket;u;u=u->next)if(u->id==id)return u;return nullptr;}
// MapAI member-transfer body: primary AiGeneral452 and Preset773; equivalent initialized prefixes.
inline void** MapAI(Unit*u){void*ai;if(u&&u->type==1&&u->data)ai=*(void**)((char*)u->data+0x38);else ai=nullptr;return(void**)((char*)ai+0x78);}
// 0x00000001403EB650
void OBJECTS_InitFunction50_HratliEnd(Op*p){auto q=GetQuest(p->game,14);if(!q)return;auto ex=&q->ex;ex->endInitialized=1;ex->x=p->x;ex->y=p->y;if(!Global(p->game,16,13)||ex->endCreated)return;if(ex->startCreated&&Server(p->game,1,ex->id)){ex->startPresent=1;return;}auto unit=SpawnMonster(p->game,p->room,p->x,p->y,253,1,-1,0);if(!unit)return;ex->id=!unit?-1:unit->id;ex->endCreated=1;unit->flags|=0x3000000;if(ex->map&&*(void**)((char*)ex->map+8)&&!ex->mapChanged){*MapAI(unit)=ex->map;ex->map=nullptr;ex->mapChanged=1;}}
