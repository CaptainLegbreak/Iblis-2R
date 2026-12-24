#include "D2Assert.h"
extern "C" void* memcpy(void*,const void*,unsigned long long);extern "C" void* memset(void*,int,unsigned long long);
// Ordinary source-anchored Populate table141648180; full primaryObjects1510/1403/00551690.
struct Seed{unsigned low,high;};struct Coords{int x,y,w,h,tx,ty,tw,th;};struct Room{char gap[0x80];Coords coords;Seed seed;};struct Control{Seed seed;};struct Game{char gap[0x106];unsigned char version;char gap107[0x20c9];Control*objects;};struct Unit{int type,index,id;unsigned mode;char gap10[0x114];unsigned flags;};struct Record{char gap[0x85];unsigned char selectable[8];char gap8D[3];int sizeX,sizeY;char tail[0xd0];};
Record* GetObject(unsigned char,unsigned); // 0x0000000140254330
// iblis: differs equivalent actual168B object-record pointer; source size90/94 and selectable85.
Unit* CreateObject(Game*,unsigned,int,int,Room*); // 0x0000000140325160
void SpawnFlies(Game*,Unit*); // 0x00000001403269E0
inline void RoomCoords(Room*r,Coords*c){D2_ASSERT(c);if(!r){memset(c,0,sizeof(*c));return;}memcpy(c,&r->coords,sizeof(*c));}
inline unsigned Random(Seed*s){unsigned long long n=(unsigned long long)s->low*0x6AC690C5+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return(unsigned)n;}
inline unsigned RandomHi(Seed*s){unsigned long long n=(unsigned long long)s->high+(unsigned long long)s->low*0x6AC690C5;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return(unsigned)n;}
inline int Chance(Seed*s,unsigned short probability){if(RandomHi(s)%100>probability)return 0;return 1;}
inline Unit* Common(Game*g,Room*r,unsigned char density,unsigned id,unsigned short probability){D2_ASSERT(g);D2_ASSERT(density<=128);auto record=GetObject(g->version,id);int sx=record->sizeX,sy=record->sizeY;Coords c;RoomCoords(r,&c);auto control=g->objects;if(!Chance(&control->seed,probability))return nullptr;int count=density*((c.w*c.h)>>7)>>8;Unit*object=nullptr;for(;count>0;--count){object=CreateObject(g,id,sx,sy,r);if(object){if(record->selectable[object->mode])object->flags|=2;else object->flags&=~2u;}}return object;}
// 0x00000001403270C0
Unit* OBJECTS_PopulateFn9_TrappedSoul(Game*g,Room*r,unsigned char density,unsigned id,unsigned short probability){D2_ASSERT(g);D2_ASSERT(density<=128);auto record=GetObject(g->version,id);int sx=record->sizeX,sy=record->sizeY;Coords c;RoomCoords(r,&c);Seed*seed;if(r)seed=&r->seed;else seed=nullptr;if(Random(seed)%100>probability)return nullptr;int count=density*((c.w*c.h)>>7)>>8;for(int i=count;i>0;--i){auto object=CreateObject(g,id,sx,sy,r);if(object){if(record->selectable[object->mode])object->flags|=2;else object->flags&=~2u;return object;}}return nullptr;}
