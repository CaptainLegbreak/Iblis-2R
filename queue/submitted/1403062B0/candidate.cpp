// Source by chat 2r-mkh0 (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
#include "D2Assert.h"
// Complete primary OutJung.cpp BuildKurast and inlined Bazaar/SpawnEx fixed-picked work.
// Current ordinary caller binds dataset+Level; modern five-slot SpawnPreset backend fixes flags15 internally.
using U64=unsigned long long; using S64=long long;
struct Level;
struct Coord{int x,y,w,h;};
struct Grid{char p[8];int width,height,count;U64*cells;int*rows;};
struct Outdoor{char p[8];Grid grid[4];};
struct Drlg{char p[0x864];int bJungleInterlink;};
struct Level{char p[0x18];Outdoor*pOutdoors;char q[4];Coord coord;char r[0x194];Drlg*pDrlg;char s[0x28];int eLevelId;};
struct Record{char p[0x24];int sizeX,sizeY;char q[0x180];};
struct D2DataTablesStrc{char p[0x14D8];Record*records;U64 count;};
struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
__forceinline D2DataTablesStrc* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
__forceinline Record* GetRecord(unsigned char v,int id){auto*t=GetTables(v);if(id<0||U64(id)>=t->count)return nullptr;return &t->records[id];}
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs fullprimary/currentwholebackend seven inputs including dataset; old three-slot callback view is partial only. All source-used inputs retained.
int sub_00000001402F41E0(unsigned char,Level*,int,int,int); // 0x00000001402F41E0
// iblis: differs fullwholebackend/currentcaller five inputs with fixed flags15 internally, dataset byte unlike older opaque view.
void sub_0000000140305BB0(unsigned char,Level*); // 0x0000000140305BB0
void sub_0000000140305DE0(unsigned char,Level*); // 0x0000000140305DE0
void sub_0000000140306000(unsigned char,Level*,int,int,int); // 0x0000000140306000
void sub_0000000140301530(char*,long long); // 0x0000000140301530
void sub_0000000140301540(U64*,U64); // 0x0000000140301540
void sub_0000000140301580(U64*,U64); // 0x0000000140301580
__forceinline U64* Cell(Grid*g,int x,int y){return &g->cells[S64(g->rows[y])+S64(x)];}
// Labelled source expansion of SpawnEx at the two observed constant picked=0, flag=false sites.
// It retains the complete primary rectangular marking and origin publication; no guessed external body.
__forceinline void PlaceFixedPreset(unsigned char v,Level*l,int nx,int ny,int id){
 auto*o=l->pOutdoors;
 const int width=GetRecord(v,id)->sizeX/8;
 const int height=GetRecord(v,id)->sizeY/8;
 for(int y=ny;y<ny+height;++y){for(int x=nx;x<nx+width;++x){
  sub_0000000140301580(Cell(&o->grid[2],x,y),983040);
  sub_0000000140301540(Cell(&o->grid[2],x,y),512);
  sub_0000000140301530((char*)Cell(&o->grid[0],x,y),0);
 }}
 sub_0000000140301530((char*)Cell(&o->grid[0],nx,ny),id);
}
__forceinline void BuildBazaar(unsigned char v,Level*l){
 int width=l->coord.w/8-1;int height=l->coord.h/8-1;
 int gateS=l->pDrlg->bJungleInterlink?1:width-1;
 int gateN=l->pDrlg->bJungleInterlink?width-1:1;
 for(int i=1;i<width;++i){
 sub_00000001402F3BA0(v,l,i,0,i==gateN?0x273:0x26B,-1,0);
 sub_00000001402F3BA0(v,l,i,height,i==gateS?0x274:0x26C,-1,0);
 }
 for(int i=1;i<height;++i){sub_00000001402F3BA0(v,l,width,i,0x26D,-1,0);sub_00000001402F3BA0(v,l,0,i,0x26E,-1,0);}
 sub_00000001402F3BA0(v,l,0,0,0x270,-1,0);sub_00000001402F3BA0(v,l,width,0,0x26F,-1,0);
 sub_00000001402F3BA0(v,l,0,height,0x272,-1,0);sub_00000001402F3BA0(v,l,width,height,0x271,-1,0);
}
// 0x00000001403062B0
void sub_00000001403062B0(unsigned char v,Level*l){
 switch(l->eLevelId){case 79:sub_0000000140305BB0(v,l);break;case 80:BuildBazaar(v,l);break;case 81:sub_0000000140305DE0(v,l);break;default:break;}
 const int right=l->coord.w/8-4;const int bottom=l->coord.h/8-4;
 switch(l->eLevelId){
 case 79:
 sub_00000001402F41E0(v,l,0x277,0,0);
 sub_0000000140306000(v,l,0x26A,0x26A,4);sub_0000000140306000(v,l,0x268,0x269,0);sub_0000000140306000(v,l,0x267,0x267,0);break;
 case 80:
 PlaceFixedPreset(v,l,3,3,0x275);sub_00000001402F3BA0(v,l,right,3,0x275,1,0);
 sub_00000001402F41E0(v,l,0x276,0,0);sub_00000001402F41E0(v,l,0x276,1,0);sub_00000001402F41E0(v,l,0x277,0,0);
 sub_0000000140306000(v,l,0x27B,0x27B,4);sub_0000000140306000(v,l,0x279,0x27A,0);sub_0000000140306000(v,l,0x278,0x278,0);break;
 case 81:
 sub_00000001402F3BA0(v,l,3,bottom,0x286,0,0);sub_00000001402F3BA0(v,l,right,bottom,0x286,1,0);
 sub_00000001402F41E0(v,l,0x287,0,0);sub_00000001402F41E0(v,l,0x287,1,0);sub_00000001402F41E0(v,l,0x277,0,0);
 sub_0000000140306000(v,l,0x28B,0x28B,4);sub_0000000140306000(v,l,0x289,0x28A,0);sub_0000000140306000(v,l,0x288,0x288,0);break;
 case 82:PlaceFixedPreset(v,l,0,0,0x28C);break;
 default:return;
 }
}

