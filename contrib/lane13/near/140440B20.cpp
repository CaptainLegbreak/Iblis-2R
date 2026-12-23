#include "D2Assert.h"
// Complete primary a3q7/a3q1 object initialization; source-anchored init table141647EF0.
struct Unit;struct Room;struct Quest;struct Bits{unsigned char*data;};struct Control{Quest*first;int unknown,picked;Bits*flags;};struct Game{char gap[0x21d8];Control*control;};
struct Unit{int type,index,id,mode;void*data;char gap18[0x10c];unsigned flags;char gap128[0x30];Unit*next;};
struct Op{Game*game;Unit*object;Room*room;char gap18[0x10];int x,y;};
struct SpawnArgs_140430680{Game*game;Room*room;void*owner;int id,enabled,zero,x,y,value;short flags;void*extra;};
Unit* Spawn(SpawnArgs_140430680*); // 0x000000014042FF30
// iblis: differs same source-proven spawn payload and pointer-prefix result as canonical void* API.
inline Unit* SpawnMonster(Game*g,Room*r,int x,int y,int id,int mode,int value,short flags){SpawnArgs_140430680 p;p.extra=nullptr;
p.enabled=mode;p.zero=0;p.id=id;p.room=r;p.value=value;p.flags=flags;p.game=g;p.owner=nullptr;p.x=x;p.y=y;return Spawn(&p);}
struct Quest{int id;char gap4[0x1c];unsigned char initialized,open;char gap22[2];int x,y;char gap2C[0x2e4];Quest*next;};
inline Quest* GetQuest(Game*g,int id){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
Room* RoomAt(Room*,int,int); // 0x000000014029DA80
// iblis: differs equivalent room pointer prefix.
// 0x0000000140440B20
void OBJECTS_InitFunction43_DarkWanderer(Op*p){auto q=GetQuest(p->game,28);if(!q)return;if(!q->open){q->initialized=1;return;}q->x=p->x+7;q->y=p->y;auto room=RoomAt(p->room,q->x,q->y);if(SpawnMonster(p->game,room,q->x,q->y,368,1,-1,0))q->open=0;q->initialized=1;}
