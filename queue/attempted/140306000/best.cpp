#include <vcruntime_new.h>
using U32=unsigned;using U64=unsigned long long;
struct Point{int x,y;};struct Seed{U32 low,high;};
struct Outdoor{char prefix[0xB0];int width,height;};
struct Level{char prefix[0x18];Outdoor*out;char gap20[0x1C4];Seed seed;};
bool sub_00000001402F3A00(unsigned char,Level*,int,int,int,int,int); // 0x1402F3A00
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x1402F3BA0
// iblis: differs complete primarySpawnEx/currentseven-slot API evidence; no droppedinputs.
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x1407D0100
extern char g_0000000141D0B100[]; // 0x141D0B100
struct Allocator{virtual void Slot0();virtual void*Allocate(U64,U64);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
inline void Free(void*p){sub_00000001407D0100();if(p)reinterpret_cast<Allocator*>(g_0000000141D0B100)->Free(p);}
inline U32 Random(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=U32(n>>32);s->low=U32(n);return U32(n);}
// Non-original signed result view: max<=0 returns0, otherwise result<=maximum-1<=INT_MAX-1.
inline int Limited(Seed*s,int maximum){if(maximum<=0)return 0;if((maximum-1)&maximum)return Random(s)%maximum;return Random(s)&(maximum-1);}
// Full primary OutJung315 SpawnRandomPreset; actual parent establishes dataset+Level+first+last+max five slots.
// Actual modern allocated Point array value-initialization uses standard placement array-new.
// 0x140306000
void sub_0000000140306000(unsigned char version,Level*level,int first,int last,int maximum){Outdoor*out=level->out;int variants=last-first+1;int spawned=0;int width=out->width;int count=out->height*width;if(count){sub_00000001407D0100();void*memory=reinterpret_cast<Allocator*>(g_0000000141D0B100)->Allocate(8ull*count,4);Point*coords=::new(memory)Point[count]();for(int i=0;i<count;++i){coords[i].x=i%width;coords[i].y=i/width;}for(int i=0;i<count;++i){int a=static_cast<int>(Limited(&level->seed,count));int b=static_cast<int>(Limited(&level->seed,count));const Point temporary=coords[a];coords[a]=coords[b];coords[b]=temporary;}for(int i=0;i<count;++i){int x=coords[i].x,y=coords[i].y;int preset=first+Limited(&level->seed,variants);if(sub_00000001402F3A00(version,level,x,y,preset,0,15)){sub_00000001402F3BA0(version,level,x,y,preset,-1,false);++spawned;if(maximum>0&&spawned>=maximum){Free(coords);return;}}}Free(coords);}}


