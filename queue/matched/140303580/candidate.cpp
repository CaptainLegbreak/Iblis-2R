#include "D2Assert.h"
// Fresh-owner complete primary OutSiege.cpp142 PlaceCaves, with actual LvlPrest getter hierarchy; replaces old anonymous physical-cursor model.
using U64=unsigned long long;
struct Coord{int x,y,w,h;};
struct Outdoor{char p[0xB0];int gridWidth,gridHeight;};
struct Level{char p[0x18];Outdoor*out;char q[4];Coord coord;char r[0x1C4];int id;};
struct Record{char p[0x1AC];};
struct D2DataTablesStrc{char p[0x14D8];Record*records;U64 count;};
struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
__forceinline D2DataTablesStrc* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
__forceinline Record* GetRecord(unsigned char v,int id){auto*t=GetTables(v);if(id<0||U64(id)>=t->count)return nullptr;return &t->records[id];}
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs Complete primary Outdoors151/actual current parent proves all seven physical inputs including dataset, Level, x,y,preset,picked,flag. Old three-slot callback view is partial only.
struct Cave{int level,arg,relative,tall,wide;};
const Cave g_0000000141731010[3]={{112,0,0,913,914},{117,0,1,983,984},{117,0,0,985,986}}; // 0x0000000141731010
// 0x0000000140303580
void sub_0000000140303580(unsigned char v,Level*l){
 Outdoor*out=l->out;
 for(int i=0;i<3;++i){
 if(l->id==g_0000000141731010[i].level){
 int preset;int x;int y;
 if(l->coord.w>l->coord.h){
 preset=g_0000000141731010[i].wide;
 GetRecord(v,preset);
 x=g_0000000141731010[i].relative?out->gridWidth-2:0;y=2;
 }else{
 preset=g_0000000141731010[i].tall;
 GetRecord(v,preset);
 x=2;y=g_0000000141731010[i].relative?out->gridHeight-2:0;
 }
 sub_00000001402F3BA0(v,l,x,y,preset,g_0000000141731010[i].arg,false);
 }}
}
