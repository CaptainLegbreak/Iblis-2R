#include "D2Assert.h"
struct Seed{unsigned low,high;};struct Coord{int x,y;};
struct Region{char gap[8];int populated;char pad[0xc];int count;char pad1[4];Coord wells[4];};
struct Control{Seed seed;int counts[8];int* ids[8];Region*regions[1024];};
struct Game{char gap[0x106];unsigned char version;char pad[0x20c9];Control*control;};
struct Level{char gap[0x1f8];int id;};struct RoomEx{char gap[0x50];unsigned flags;char pad[0x3c];Level*level;};
struct Room{char gap[0x18];RoomEx*ex;char pad[0x80];Seed seed;};
struct Path{char gap[2];unsigned short x;char pad[2];unsigned short y;};struct StaticPath{char gap[0x10];int x,y;};
struct Unit{unsigned type;int classId,id;unsigned mode;char gap[0x28];union{Path*path;StaticPath*stat;};char pad[0xe4];unsigned flags;};
struct Record{char gap[0x85];unsigned char selectable[8];char pad[3];int sx,sy;};
Record*GetRecord(unsigned char,unsigned); // 0x0000000140254330
// iblis: differs same actual record viewed through consumed fields only; canonical record extent168.
Unit*SpawnWell(Game*,int,int,int,Room*,int); // 0x0000000140325470
// Current complete source-known fixed CanSpawnWell specialization: callback336E40 is a direct call, not an omitted seventh formal.
__forceinline int LevelId(Room*r){if(!r)return 0;D2_ASSERT(r->ex);if(r->ex->flags&0x800000)return 0;return r->ex->level->id;}
// Complete actual Objects.cpp1122 unsigned OBJECTS_RollSeedHi_Inline, high then low.
__forceinline unsigned Random(Seed*s){auto v=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(v>>32);s->low=(unsigned)v;return(unsigned)v;}
__forceinline unsigned Type(Unit*u){if(!u)return 6;return u->type;}
__forceinline int X(Unit*u){if(Type(u)==2||(Type(u)>3&&Type(u)<=5))return u->stat->x;if(u->path)return u->path->x;return 0;}
__forceinline int Y(Unit*u){if(Type(u)==2||(Type(u)>3&&Type(u)<=5))return u->stat->y;if(u->path)return u->path->y;return 0;}
__forceinline bool CannotSpawn(Game*g,int level){D2_ASSERT(g);auto r=g->control->regions[level];return r->count==4||r->count>r->populated/8;}
__forceinline void SetCoordinates(Game*g,int level,int x,int y){auto r=g->control->regions[level];if(r->count<4){r->wells[r->count].x=x;r->wells[r->count].y=y;++r->count;}}
// Complete primary Objects.cpp1692 PopulateFn8, modern fixed spawn callback contract and ordinary source layouts.
// 0x0000000140327420
Unit* OBJECTS_PopulateFn8_Well(Game*g,Room*room,unsigned char density,int id,unsigned short chance){D2_ASSERT(g);int level=LevelId(room);if(CannotSpawn(g,level))return nullptr;D2_ASSERT(density<=128);auto row=GetRecord(g->version,id);int sx=row->sx,sy=row->sy;Seed*seed=room?&room->seed:nullptr;if((unsigned)Random(seed)%100>chance)return nullptr;Unit*u=SpawnWell(g,id,2*sx+1,2*sy+1,room,level);if(u){unsigned mode=u?u->mode:0;if(row->selectable[mode])u->flags|=2;else u->flags&=~2u;SetCoordinates(g,level,X(u),Y(u));}return u;}



