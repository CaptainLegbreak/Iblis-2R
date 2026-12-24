#include "D2Assert.h"
struct Seed{unsigned low,high;};
struct Control{Seed seed;int counts[8];int* ids[8];};
struct Game{char gap[0x106];unsigned char version;char pad[0x20c9];Control*control;};
struct Shrine{char gap[0x18];unsigned minLevel;};
struct Tables{char gap[0x19e8];Shrine*shrines;unsigned long long count;};
struct Slot{Tables*t;void*other;};
extern Slot g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs natural Win64 data-bank slot and shrine-record views, same actual global.
__forceinline unsigned Random(Seed*s){unsigned long long v=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(v>>32);s->low=(unsigned)v;return(unsigned)v;}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if(max&(max-1))return Random(s)%max;return Random(s)&(max-1);}
__forceinline Tables* GetTables(unsigned char v){D2_ASSERT(static_cast<unsigned char>(v-1)<=2);return g_aDataTables[v].t;}
__forceinline Shrine* Record(unsigned char v,unsigned id){auto t=GetTables(v);D2_ASSERT((unsigned long long)id<t->count);return&t->shrines[id];}
// Complete ordinary Objects.cpp670 selector. Current caller/entry proves modern game,class,level order, old unused room absent.
// 0x0000000140323560
int OBJECTS_GetShrineId(Game*game,unsigned char cls,unsigned level){if(!cls||cls>4)cls=2;Control*c=game->control;if(c->counts[cls]){int retries=8;int id;do{int count=c->counts[cls];Control*control=game->control;unsigned index=Limited(&control->seed,count);id=c->ids[cls][index];if(!id)id=1;if(level>=Record(game->version,id)->minLevel)break;--retries;}while(retries>0);return id;}D2_ASSERT(false);return 0;}

