#include "D2Assert.h"
struct Seed{unsigned low,high;};struct Coord{int x,y;};
struct Region{int act,processed,populated,themed,healing,shrines,wells,trap;Coord wellCoords[4];Coord coords[10];};
struct Control{Seed seed;int counts[8];int* ids[8];Region*regions[1024];};
struct Game{char gap[0x106];unsigned char version;char pad[0x20c9];Control*control;};
struct Level{char gap[0x1f8];int id;};struct RoomEx{char gap[0x50];unsigned flags;char pad[0x3c];Level*level;};
struct Room{char gap[0x18];RoomEx*ex;char pad[0x80];Seed seed;};
struct Path{char gap[2];unsigned short x;char pad[2];unsigned short y;};struct StaticPath{char gap[0x10];int x,y;};
struct Data{char gap[8];unsigned char interact;char pad[7];void*shrine;};
struct Unit{unsigned type;int classId,id;unsigned mode;Data*data;char gap[0x20];union{Path*path;StaticPath*stat;};char pad[0xe4];unsigned flags;char tail[0x95];unsigned char version;};
struct Record{char gap[0x85];unsigned char selectable[8];char pad[3];int sx,sy;char pad98[0xa0];int subclass;unsigned char side;};
Record*GetRecord(unsigned char,unsigned); // 0x0000000140254330
// iblis: differs same actual record viewed through consumed fields only; canonical record extent168.
Unit*SpawnShrine(Game*,int,int,int,Room*,int,int); // 0x0000000140325DB0
// Current complete source-known fixed CanSpawnShrine specialization: callback336EA0 is a direct call, not an omitted eighth formal.
__forceinline int LevelId(Room*r){if(!r)return 0;D2_ASSERT(r->ex);if(r->ex->flags&0x800000)return 0;return r->ex->level->id;}
// Complete actual Objects.cpp1122 unsigned OBJECTS_RollSeedHi_Inline, high then low.
__forceinline unsigned Random(Seed*s){auto v=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(v>>32);s->low=(unsigned)v;return(unsigned)v;}
__forceinline unsigned Type(Unit*u){if(!u)return 6;return u->type;}
__forceinline int X(Unit*u){if(Type(u)==2||(Type(u)>3&&Type(u)<=5))return u->stat->x;if(u->path)return u->path->x;return 0;}
__forceinline int Y(Unit*u){if(Type(u)==2||(Type(u)>3&&Type(u)<=5))return u->stat->y;if(u->path)return u->path->y;return 0;}

unsigned char Interact(Unit*); // 0x0000000140236B10
int GetShrineId(Game*,unsigned char,unsigned); // 0x0000000140323560
struct Shrine{char gap[0x18];unsigned minLevel;};struct Tables{char gap[0x19e8];Shrine*shrines;unsigned long long count;};struct Slot{Tables*t;void*other;};
extern Slot g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs natural Win64 bank slot and consumed shrine record view.
__forceinline Shrine* ShrineRecord(unsigned char v,unsigned id){D2_ASSERT(static_cast<unsigned char>(v-1)<=2);auto t=g_aDataTables[v].t;D2_ASSERT((unsigned long long)id<t->count);return&t->shrines[id];}
__forceinline void SetInteract(Unit*u,unsigned char n){D2_ASSERT(u);if(u->type==2){u->data->interact=n;return;}D2_ASSERT(false);}
__forceinline void SetShrine(Unit*u,Shrine*r){D2_ASSERT(u);if(u->type==2){u->data->shrine=r;return;}D2_ASSERT(false);}
__forceinline void Subclass(Unit*u){int id=GetRecord(u->version,u->classId)->subclass;if(!id||id>=573)id=84;u->classId=id;}
__forceinline bool Force(Game*g,int level){auto r=g->control->regions[level];return r->populated>0&&(r->processed<<7)/r->populated>96&&!r->healing;}
__forceinline void Increase(Game*g,int level){++g->control->regions[level]->healing;}
__forceinline void Coordinates(Game*g,int level,int x,int y){auto r=g->control->regions[level];if(r->shrines>=10)return;r->coords[r->shrines].x=x;r->coords[r->shrines].y=y;++r->shrines;}
// Complete primary Objects.cpp2380. Modern fixed spawn specialization retains all seven real formals.
// 0x0000000140327690
Unit* OBJECTS_PopulateFn2_WaypointShrine(Game*g,Room*room,int unused,int id,unsigned short probability){D2_ASSERT(g);auto row=GetRecord(g->version,id);int sx=row->sx,sy=row->sy;int level=LevelId(room);Seed*seed=room?&room->seed:nullptr;unsigned roll=Random(seed);unsigned char force=0;int retries=3;if(Force(g,level)){force=1;retries=30;}else if(roll%100>probability)return nullptr;if(g->control->regions[level]->shrines==10)return nullptr;while(retries>0){auto u=SpawnShrine(g,id,sx,sy,room,row->side,level);if(u){unsigned mode=u?u->mode:0;if(row->selectable[mode])u->flags|=2;else u->flags&=~2u;if(Interact(u)!=2){if(force){Subclass(u);GetShrineId(g,2,1);SetInteract(u,2);SetShrine(u,ShrineRecord(g->version,2));Increase(g,level);}}else Increase(g,level);Coordinates(g,level,X(u),Y(u));return u;}--retries;}return nullptr;}
