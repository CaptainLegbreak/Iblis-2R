#include "D2Assert.h"
using U64=unsigned long long;using S64=long long;
extern "C" void*memcpy(void*,const void*,U64);
#pragma intrinsic(memcpy)
struct Seed{unsigned low,high;};struct Grid{char prefix[8];int width,height,count;U64*cells;int*rows;};struct Outdoor{unsigned flags;Grid grids[4];int width,rooms,gridWidth,gridHeight;};struct Level{char prefix[0x18];Outdoor*out;char gap20[0x1C4];Seed seed;char gap1EC[0xC];int id;};
void sub_0000000140304900(unsigned char,Level*,int); // 0x140304900
struct Owner_140304C30;
int sub_0000000140304C30(unsigned char,Owner_140304C30*,int,int); // 0x140304C30
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x1402F3BA0
// iblis: differs completeprimarySpawnEx and currentseven-slot canonicalAPI proof, no inputsomitted.
inline U64 Cell(Grid*g,S64 x,S64 y){return g->cells[x+g->rows[y]];}
inline int River(int x,Level*l){Outdoor*o=l->out;for(int y=0;y<o->gridHeight;++y){if(Cell(&o->grids[2],x,y)&2)return 0;if(Cell(&o->grids[2],x+1,y)&2)return 0;}return 1;}
inline unsigned RandomHigh(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=unsigned(n>>32);s->low=unsigned(n);return unsigned(n);}
// Equivalent actual two-DWORD Seed update, from full RollSeedInline antecedent; no misaligned U64 pointer access.
inline U64 Random64(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=unsigned(n>>32);s->low=unsigned(n);return n;}
inline int Bloodmoor(Level*l){if(!l)return 0;return l->id==2;}
inline int Cliff(unsigned char v,Level*l,int x,int y){return sub_0000000140304C30(v,reinterpret_cast<Owner_140304C30*>(l),x,y);}
// Full primary OutDesr709..804, River425 and exactCliffCaves matched304C30. Act1 exactparent proves dataset+Level inputs.
// 0x140304CC0
void sub_0000000140304CC0(unsigned char version,Level*level){if(level->id==39)return;int x,y;Outdoor*out=level->out;if(out->flags&0xC){x=out->gridWidth-2;if(River(x,level))sub_0000000140304900(version,level,x);}if((out->flags&0x20)&&!(out->flags&0x40)){int added=0;if(RandomHigh(&level->seed)&1){for(x=0;x<out->gridHeight;++x){if(added)break;for(y=0;y<out->gridWidth;++y){if(added)break;added=Cliff(version,level,x,y);}}}else{for(y=0;y<out->gridHeight;++y){if(added)break;for(x=0;x<out->gridWidth;++x){if(added)break;added=Cliff(version,level,x,y);}}}D2_ASSERT(added);}if((out->flags&0x1C)&&!(out->flags&0x40)){int cornerX=out->gridWidth-((out->flags&0x10)?4:5);int cornerY=out->gridHeight-4;const int random=int(Random64(&level->seed)&3);const int presetId=Bloodmoor(level)+0x33;if(random/2)cornerY=3;if(random%2)cornerX=3;sub_00000001402F3BA0(version,level,cornerX,cornerY,presetId,-1,false);out->flags|=0x40;}}






