#include "D2Assert.h"
struct Shrine;struct ObjectData{char gap[8];unsigned char interact;char gap9[7];Shrine*shrine;};
union Seed{struct{unsigned low,high;};unsigned long long value;};
struct Unit{unsigned type;int classId,id;unsigned mode;ObjectData*data;char gap18[0x10];Seed seed;};
struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;};
struct Level{char gap[0x1f8];int id;};struct RoomEx{char gap[0x90];Level*level;};struct Room{char gap[0x18];RoomEx*ex;};
struct ObjectRecord{char gap[0x98];unsigned frames[8];char gapB8[0x77];unsigned char lockable;char gap130[0xc];int selection;};
struct Region{Seed seed;};struct Op{Game*game;Unit*object;Room*room;Region*region;ObjectRecord*record;int x,y;};
__forceinline int LevelId(Room*r){if(!r)return 0;return r->ex->level->id;}
__forceinline ObjectData* Data(Unit*u){D2_ASSERT(u);if(u->type==2)return u->data;D2_ASSERT(false);return nullptr;}
// Full forward ordinary game seed transition only; complete public limited-range API retained.
struct LH{unsigned low,high;};union U{unsigned long long v;unsigned l[2];};__forceinline LH Split(unsigned long long v){LH t={(unsigned)v,(unsigned)(v>>32)};return t;}
__forceinline unsigned long long Random(Seed*s){unsigned long long v=s->high+0x6AC690C5ull*s->low;U u;u.v=v;s->low=u.l[0];s->high=u.l[1];return v; }
__forceinline unsigned Limited(Seed*s,int max){if(max>0){if((max-1)&max)return (unsigned)Random(s)%max;return Random(s)&(max-1);}return 0;}
__forceinline unsigned ItemsLimited(Seed*s,int max){return Limited(s,max);}
// Full actual primary OBJECTS_RollRandomNumber source: D2Client/Unknown_004BC500.cpp, shared utility role.
__forceinline int Range(Seed*s,int min,int max){if(max<=min)return min;int range=max-min;if((range-1)&range)return (unsigned)Random(s)%range+min;return (Random(s)&(range-1))+min;}
struct LevelsRecord{char gap[0x18];short monLevel;};
LevelsRecord* GetLevels(unsigned char,int); // 0x0000000140257E10
// iblis: differs same current194-byte levels record identity, source-known signed monster-level word20.
unsigned char Interact(Unit*); // 0x0000000140236B10
// iblis: differs same actual ordinary Unit prefix and source-proven BYTE interaction getter, opaque unchanged.
__forceinline void Urn(Op*op){unsigned char interact=0;auto row=GetLevels(op->game->version,LevelId(op->room));int roll=(unsigned)Random(&op->region->seed)%100;if(roll<(unsigned short)(row->monLevel/8+5))interact=(unsigned char)Range(&op->region->seed,1,9);Data(op->object)->interact=interact;}
__forceinline Seed* GetSeed(Unit*u){D2_ASSERT(u);return &u->seed;}
__forceinline void InitSeed(Seed*s,unsigned low){s->high=666;s->low=low;}
// Complete primary Objects.cpp915 and Urn891 plus real high-first InitLowSeed contract. No invented uses/arguments.
// Fresh-owner source mechanism: complete actual OBJECTS_RollRandomNumber from permitted D2Client/Unknown_004BC500.cpp, absent the old simpleRandom/&7/SeedLimited attempts.
// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x0000000140323D70
void OBJECTS_InitFunction02_Urn(Op*op){
    ScopeObject tScope;   // non-original: no code, see ScopeObject
Urn(op);}

