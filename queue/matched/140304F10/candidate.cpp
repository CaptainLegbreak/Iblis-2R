#include "D2Assert.h"
// Full primary OutWild288..340 TownTransitionsAndCaves + TestSpawnRiver63 and Drlg1053 GetLevel.
// Earlier UNTRIED hold is resolved by complete ownedFarAway716 body and this complete caller: four consumed/setup inputs, localfixed picked=-1/offset1/flags15, same modern specialization principle as Shrine630 one-input/fixed5.
using U64=unsigned long long;using S64=long long;
struct Coord{int x,y,width,height;};
struct Grid{int x,y,width,height,flags;U64*cells;int*rows;};
struct Outdoor{unsigned flags;Grid grids[4];int width,count,gridWidth,gridHeight;};
struct Drlg;
struct Level{char p[0x18];Outdoor*out;int unused20;Coord coord;char q[0x184];Level*next;char r[8];Drlg*drlg;char s[0x28];int id;};
struct Drlg{char p[0x868];Level*levels;};
struct D2DrlgStrc;struct D2DrlgLevelStrc;
D2DrlgLevelStrc* sub_0000000140258560(unsigned char,D2DrlgStrc*,int); // 0x0000000140258560
// iblis: differs Complete primaryDrlg1053/AllocLevel and exact259190/owncurrentcall prove version,Drlg,levelId ->Level; oldopaque unnamed views are same gameplayprefix. No callee body change.
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs Fullprimary/current calls prove seven physical inputs including dataset,Level,x,y,preset,picked,bool; old3slot callback view is partial only. Allusedinputs retained.
int sub_00000001402F41E0(unsigned char,Level*,int,int,int); // 0x00000001402F41E0
// iblis: differs Fullcurrentfive-slot SpawnPreset fixes flags15 internally; actualdataset-byte/Levelprefix and allfiveusedinputs retained.
int sub_00000001402F3F10(unsigned char,Level*,Coord*,int); // 0x00000001402F3F10
// Actual completeowned716B FarAway target consumes firstfour inputs only and fixes picked=-1/offset1/flags15 locally; completecaller sets allfour. No unused liveinput dropped/carrier invented, opaque implementation.
void sub_0000000140304900(unsigned char,Level*,int); // 0x0000000140304900
__forceinline U64 Cell(Grid*g,int x,int y){return g->cells[S64(g->rows[y])+x];}
__forceinline int TestRiver(int x,Level*l){auto*out=l->out;for(int y=0;y<out->gridHeight;++y){if(Cell(&out->grids[2],x,y)&2)return 0;if(Cell(&out->grids[2],x+1,y)&2)return 0;}return 1;}
__forceinline Level*GetLevel(unsigned char v,Drlg*d,int id){for(Level*l=d->levels;l;l=l->next)if(l->id==id)return l;return reinterpret_cast<Level*>(sub_0000000140258560(v,reinterpret_cast<D2DrlgStrc*>(d),id));}
// 0x0000000140304F10
void sub_0000000140304F10(unsigned char v,Level*l){
 if(l->id==39)return;
 Outdoor*out=l->out;
 if(out->flags&0x10){const int x=out->gridWidth/2-1;if(TestRiver(x,l))sub_0000000140304900(v,l,x);}
 if(out->flags&0x80)sub_00000001402F3BA0(v,l,0,0,3,1,false);
 if(out->flags&0x100)sub_00000001402F3BA0(v,l,out->gridWidth-7,0,3,2,false);
 if(out->flags&0x200)sub_00000001402F3BA0(v,l,0,1,2,1,false);
 if(out->flags&0x400)sub_00000001402F3BA0(v,l,0,out->gridHeight-6,2,1,false);
 if(!(out->flags&0x40)){
 int added=0;
 if(l->id==2){Coord*coords=&GetLevel(v,l->drlg,1)->coord;added=sub_00000001402F3F10(v,l,coords,0x34);}
 else added=sub_00000001402F41E0(v,l,0x33,-1,1);
 D2_ASSERT(added);out->flags|=0x40;
 }
}
