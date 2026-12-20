#include "D2Assert.h"
extern "C" void* memset(void*,int,unsigned long long);
using U64=unsigned long long;struct Coord{int x,y,width,height;};struct Point{int x,y;};struct Grid{int x,y,width,height,flags;U64*cells;int*rows;};struct Seed{unsigned low,high;};struct Outdoor{unsigned flags;Grid grids[4];int width,count,gridWidth,gridHeight;};struct Level{char prefix[0x18];Outdoor*out;int unused20;Coord coord;char gap34[0x1B0];Seed seed;char gap1EC[0xC];int id;};
struct Record{char p[0x24];int sizeX,sizeY;char rest[0x180];};struct D2DataTablesStrc{char prefix[0x14D8];Record*records;U64 count;};struct D2DataTablesSlotStrc{D2DataTablesStrc*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
__forceinline Record*GetRecord(unsigned char v,int id){D2_ASSERT(v>=1&&v<=3);if(id>=0){auto t=g_aDataTables[v].tables;if(static_cast<U64>(id)<t->count)return &t->records[id];}return nullptr;}
void sub_00000001402F5850(unsigned char,Level*); // 0x00000001402F5850
void sub_00000001403038C0(unsigned char,Level*); // 0x00000001403038C0
void sub_00000001403036A0(unsigned char,Level*); // 0x00000001403036A0
void sub_0000000140303580(unsigned char,Level*); // 0x0000000140303580
void sub_0000000140303E60(unsigned char,Level*); // 0x0000000140303E60
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs Full primary Outdoors151/current completecaller prove actual seven inputs, dataset and Level prefix views correct old weak three-input address-only declarations. No inputs omitted.
int sub_00000001402F41E0(unsigned char,Level*,int,int,int); // 0x00000001402F41E0
// iblis: differs Complete known501B source-role ABI proves modern dataset,Level,id,picked,offset with flags15 inside callee. Old opaquecontext/Unitprefix weak views, all five actual inputs retained.
// Verified canonical callbacks are stored only, never invoked here; their complete actual declarations are retained. No downstream implementation or clobber model is asserted.
struct Owner_140303D20;
bool sub_0000000140303D20(Owner_140303D20*,int,int,int,int,U64); // 0x0000000140303D20
struct D2LevelContext;
int sub_0000000140303C80(D2LevelContext*,int,int); // 0x0000000140303C80
struct Owner1402F38F0;struct Owner_1402F3960;
void sub_00000001402F38F0(Owner1402F38F0*,int,int); // 0x00000001402F38F0
void sub_00000001402F3960(Owner_1402F3960*,int,int); // 0x00000001402F3960
using StoredCallback=void(*)();
// Full D2DrlgOutdoor.h12 context: natural padding before callback slots; the two unused callback slots stay zero through original whole-object memset.
struct Context{Level*level;int*dimensions;Grid*grid0,*grid2;int target,best,start;StoredCallback unused30,unused38,testBorder,presetId,alter,blank,spawn;};
void sub_00000001402FE970(unsigned char,Context*); // 0x00000001402FE970
// iblis: differs Independently matched2F4F10 proves physical dataset-context pair and full104B record. Old void* context and different named callback views preserve the same pointer prefix; no downstream implementation modeled.
inline U64 Cell(Grid*g,int x,int y){return g->cells[static_cast<long long>(g->rows[y])+x];}
const Point g_0000000141731200[12]={{-1,0},{0,-1},{1,0},{0,1},{0,-1},{1,0},{0,1},{-1,0},{-1,0},{0,-1},{1,0},{0,1}}; // 0x0000000141731200
struct Special{int level,tall,wide,arg,unused10,count,required;};
const Special g_0000000141731050[15]={
{111,955,956,0,25,1,1},{112,955,956,0,25,1,1},{117,955,956,1,25,1,1},{112,953,953,-1,25,1,1},{117,954,954,-1,25,1,1},{111,944,947,-1,10,1,0},{111,942,945,-1,20,4,0},{111,943,946,-1,20,4,0},{112,941,941,-1,10,1,0},{112,939,939,-1,8,1,0},{112,940,940,-1,15,5,0},{117,948,948,-1,9,4,0},{117,949,949,-1,9,4,0},{117,950,950,-1,9,4,0},{117,951,951,-1,5,3,0}}; // 0x0000000141731050
__forceinline void SiegeToTown(unsigned char v,Level*l){auto out=l->out;D2_ASSERT(out);auto record=GetRecord(v,0x361);D2_ASSERT(record);int step=record->sizeX/8;int x=out->gridWidth-step;for(int i=0;i<15;++i){D2_ASSERT(x>=0);sub_00000001402F3BA0(v,l,x,0,0x361+i,0,false);x-=step;}}
__forceinline void Connect(unsigned char v,Level*l){D2_ASSERT(l);D2_ASSERT(l->id==111);auto out=l->out;D2_ASSERT(out);auto record=GetRecord(v,0x370);D2_ASSERT(record);int x=out->gridWidth-record->sizeX/8;int y=out->gridHeight-record->sizeY/8;sub_00000001402F3BA0(v,l,x,y,0x370,-1,false);sub_00000001402F3BA0(v,l,x,y-2,0x380,-1,false);}
__forceinline void Secondary(unsigned char v,Level*l){if(l->id==110)return;auto out=l->out;Context context;memset(&context,0,sizeof(context));context.level=l;context.dimensions=&out->width;context.grid0=&out->grids[0];context.grid2=&out->grids[2];context.testBorder=reinterpret_cast<StoredCallback>(sub_0000000140303D20);context.alter=reinterpret_cast<StoredCallback>(sub_00000001402F38F0);context.blank=reinterpret_cast<StoredCallback>(sub_00000001402F3960);context.spawn=reinterpret_cast<StoredCallback>(sub_00000001402F3BA0);context.presetId=reinterpret_cast<StoredCallback>(sub_0000000140303C80);context.best=-1;context.start=12;sub_00000001402FE970(v,&context);}
__forceinline void SpecialPresets(unsigned char v,Level*l){int tall=l->coord.width<l->coord.height;for(int i=0;i<15;++i){const auto&entry=g_0000000141731050[i];if(l->id==entry.level){int preset=tall?entry.tall:entry.wide;int arg=entry.arg;int placed=0;for(int j=0;j<entry.count;++j)placed=sub_00000001402F41E0(v,l,preset,arg,0);D2_ASSERT(placed||!entry.required);}}}
__forceinline void Ravine(unsigned char v,Level* pLevel)
{
    Outdoor* pInfo = pLevel->out;
    int nRight = pInfo->gridWidth - 2;
    int x = nRight;
    int y = 0;
    int nBottom = pInfo->gridHeight - 2;
    int bTundra = pLevel->id == 117;
    int nKindBase = bTundra ? 0x3BD : 0x371;
    int nPresetBase = bTundra ? 0x3C9 : 0x37D;

    while (x != 0 || y != nBottom)
    {
        const int nEntry = Cell(&pInfo->grids[0], x, y);
        sub_00000001402F3BA0(v,pLevel,x, y, nEntry - nKindBase + nPresetBase, -1,false);
        x += 2 * g_0000000141731200[nEntry - nKindBase].x;
        y += 2 * g_0000000141731200[nEntry - nKindBase].y;
    }

    sub_00000001402F3BA0(v,pLevel,nRight, 0, bTundra ? 0x3D6 : 0x38A, -1,false);
    sub_00000001402F3BA0(v,pLevel,0, nBottom, bTundra ? 0x3D5 : 0x389, -1,false);
}
// Complete primary OutSiege628, with full actual helper bodies: SiegeToTown600, Ravine310, Connect561, Secondary399, Special443. All source callbacks stay opaque and only their addresses are stored.
// 0x0000000140304160
void sub_0000000140304160(unsigned char version,Level*level){if(level->id==110){SiegeToTown(version,level);return;}sub_00000001402F5850(version,level);sub_00000001403038C0(version,level);Ravine(version,level);sub_00000001403036A0(version,level);sub_0000000140303580(version,level);if(level->id==111)Connect(version,level);Secondary(version,level);sub_0000000140303E60(version,level);SpecialPresets(version,level);}
