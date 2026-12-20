#include "D2Assert.h"
struct Tile { unsigned char prefix[0x20]; int rarity; };
struct Project;
struct Seed { unsigned low,high; };
struct Room { unsigned char prefix[0x30]; Seed seed; unsigned char gap[0x78]; Project* projects[32]; };
static_assert(__builtin_offsetof(Room,projects)==0xB0,"projects");
int sub_0000000140CA19F0(Project**,int,int,int,Tile**); // 0x0000000140CA19F0
// iblis: differs full current lookup body proves five incoming inputs and local fixed maximum40; classic sixth maximum is not consumed.
inline unsigned __int64 Random(Seed* seed) { unsigned __int64 n=seed->high+0x6AC690C5ui64*seed->low; seed->low=(unsigned)n; seed->high=(unsigned)(n>>32); return n; }
inline unsigned Limited(Seed* seed,int maximum) { if(maximum<=0)return 0; if((maximum-1)&maximum)return (unsigned)Random(seed)%maximum; return (unsigned)Random(seed)&(maximum-1); }
inline int Rarity(Tile* tile) { return tile->rarity; }
// Complete RoomTile.cpp195 source, current packed tile word widened to U64; actual room projects[32] and local result[40] extents.
// 0x00000001402F9CB0
Tile* sub_00000001402F9CB0(Room* room,int type,unsigned __int64 packed)
{
 Tile* entries[40];
 const unsigned char style=packed?(unsigned char)(packed>>20)&0x3F:0;
 const unsigned char sequence=packed?(unsigned char)(packed>>8):0;
 const unsigned count=sub_0000000140CA19F0(room->projects,type,style,sequence,entries);
 if(!count) { D2_ASSERT(sub_0000000140CA19F0(room->projects,10,0,0,entries)); return entries[0]; }
 int total=0;
 for(unsigned i=0;i<count;++i) { D2_ASSERT(entries[i]); total+=Rarity(entries[i]); }
 int random=Limited(&room->seed,total)+1;
 int index=0;
 while(total && count>1 && random>0) { random-=Rarity(entries[index]); ++index; }
 if(index)--index;
 return entries[index];
}
