#include "D2Assert.h"
// Full primary OutSiege.cpp506 PlacePrisons. Exact304160 and ordinary matched303DB0 prove dataset/Level and four-slot PlacePrisonAtCell ABI.
using U64=unsigned long long;using U32=unsigned;
struct Seed{U32 low,high;};
struct Outdoor{char p[0xB0];int gridWidth,gridHeight;};
struct Level{char p[0x18];Outdoor*out;char q[0x1C4];Seed seed;char r[0xC];int id;};
struct Owner1402F38F0;
int sub_0000000140303DB0(unsigned char,Owner1402F38F0*,int,int); // 0x0000000140303DB0
__forceinline U64 Random(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=U32(n>>32);s->low=U32(n);return n;}
__forceinline U32 Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return U32(Random(s))%max;return Random(s)&(max-1);}
__forceinline U32 InlineRandom(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=U32(n>>32);s->low=U32(n);return U32(n);}
__forceinline U32 InlineLimited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return InlineRandom(s)%max;return InlineRandom(s)&(max-1);}
// 0x0000000140303E60
void sub_0000000140303E60(unsigned char v,Level*l){
 if(l->id!=111)return;
 Outdoor*info=l->out;D2_ASSERT(info);
 int placed;int i;
 for(i=0,placed=0;i<90&&placed<3;++i){
 const int x=2*Limited(&l->seed,info->gridWidth/2);
 const int y=2*Limited(&l->seed,info->gridHeight/2);
 if(sub_0000000140303DB0(v,reinterpret_cast<Owner1402F38F0*>(l),x,y))++placed;
 }
 // Labelled modern local hoist: actual offsets are doubled once before traversal, rather than at every cell.
 const int offsetX=2*InlineLimited(&l->seed,info->gridWidth/2);
 const int offsetY=2*InlineLimited(&l->seed,info->gridHeight/2);
 for(int y=0;y<info->gridHeight&&placed<3;++y){
 for(int x=0;x<info->gridWidth&&placed<3;++x){
 const int nx=(x+offsetX)%info->gridWidth;
 const int ny=(y+offsetY)%info->gridHeight;
 if(sub_0000000140303DB0(v,reinterpret_cast<Owner1402F38F0*>(l),nx,ny))++placed;
 }}
 D2_ASSERT(placed>=3);
}
