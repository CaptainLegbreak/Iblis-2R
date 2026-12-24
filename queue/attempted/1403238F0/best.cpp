#include "D2Assert.h"
struct Shrine;struct ObjectData{char gap[8];unsigned char interact;char gap9[7];Shrine*shrine;};
struct Seed{unsigned low,high;};
struct Unit{unsigned type;int classId,id;unsigned mode;ObjectData*data;char gap18[0x10];Seed seed;};
struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;};
struct Level{char gap[0x1f8];int id;};struct RoomEx{char gap[0x90];Level*level;};struct Room{char gap[0x18];RoomEx*ex;};
struct ObjectRecord{char gap[0x98];unsigned frames[8];char gapB8[0x77];unsigned char lockable;char gap130[0xc];int selection;};
struct Region{Seed seed;};struct Op{Game*game;Unit*object;Room*room;Region*region;ObjectRecord*record;int x,y;};
__forceinline int LevelId(Room*r){if(!r)return 0;return r->ex->level->id;}
__forceinline ObjectData* Data(Unit*u){D2_ASSERT(u);if(u->type==2)return u->data;D2_ASSERT(false);return nullptr;}
// Full forward ordinary game seed transition only; complete public limited-range API retained.
__forceinline unsigned long long Random(Seed*s){unsigned long long v=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)v;s->high=(unsigned)(v>>32);return v;}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;unsigned v=(unsigned)Random(s);if((max&(max-1))==0)return v&(max-1);return v%max;}
__forceinline unsigned Range(Seed*s,int min,int max){return Limited(s,max-min)+min;}
struct Shrine{char gap[0x18];unsigned minLevel;};
struct Tables{char gap[0x19e8];Shrine*shrines;unsigned long long count;};struct Slot{Tables*t;void*other;};
extern Slot g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs same actual sixteen-byte data-bank slots, shrine base19E8/count19F0 and1C-byte records.
int GetShrineId(Game*,unsigned char,int); // 0x0000000140323560
// Full current caller proves modern three-slot order game/class/level (old unused room absent and class moved fromR9 toRDX); ordinary shrine-selection role stays opaque.
__forceinline Tables* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
__forceinline int Count(unsigned char v){return (int)GetTables(v)->count;}
__forceinline Shrine* Record(unsigned char v,unsigned id){auto t=GetTables(v);D2_ASSERT((unsigned long long)id<t->count);return &t->shrines[id];}
__forceinline void SetShrine(Unit*u,Shrine*record){D2_ASSERT(u);if(u->type==2){u->data->shrine=record;return;}D2_ASSERT(false);}
// Complete primary Objects.cpp818 with actual modern bank/count/record layouts. Ordinary forward RNG only; no mathematical hardness/cryptographic objective.
// 0x00000001403238F0
void OBJECTS_InitFunction01_Shrine(Op*op){int selection=op->record->selection;unsigned level=LevelId(op->room);int id;if(selection){int cls;switch(selection){case 1:cls=2;break;case 2:cls=3;break;default:cls=4;if((unsigned)Random(&op->region->seed)%10==0)cls=1;break;}id=GetShrineId(op->game,(unsigned char)cls,level);}else{int retries=8;unsigned randomLevel=LevelId(op->room);do{int count=Count(op->game->version)-1;id=Limited(&op->region->seed,count)+1;if(randomLevel>=Record(op->game->version,id)->minLevel)break;--retries;}while(retries>0);}if(id==5)id=3;else if(id==4)id=2;else if(id==16)id=18;Data(op->object)->interact=(unsigned char)id;SetShrine(op->object,Record(op->game->version,id));}
