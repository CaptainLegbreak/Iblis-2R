// Full primary OutRoom.cpp45 + actual MarkRoads/GenerateDirtPath Unknown_006808F0.cpp90/141.
#include "D2Assert.h"
extern "C" void* __cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
using U64=unsigned long long;
struct Room;struct Vertex{char gap0[0x10];Vertex*next;};
struct Rect{int x,y,width,height;};
struct Grid{int x,y,width,height,count;int gap14;U64*cells;int*rowOffsets;};
struct Outdoor{Grid types,walls,floor,road;char gapA0[0x24];int tileInfo,theme,picked;};
struct Roads{char gap0[0x330];int count;};
struct Level{char gap0[0x18];Roads*roads;char gap20[0x1C0];int type;char gap1E4[0x14];int id;};
struct Room{char gap0[0x40];Outdoor*outdoor;char gap48[8];unsigned flags;char gap54[0xC];Rect coords;char gap70[0x20];Level*level;};
struct Def{char gap0[0x40];int waypoint,shrine;};
struct Context{Room*room;Outdoor*outdoors[4];Grid*walls[4];Grid*floor;void*unknown50;int layers,index,theme;unsigned picked;};
static_assert(sizeof(Context)==0x68,"sourcecontextprefix");
unsigned char ActNo(unsigned char,int); // 0x1402593D0
struct Record1402A06A0;
Record1402A06A0* sub_00000001402A06A0(unsigned char,int); // 0x1402A06A0
void sub_0000000140301BA0(Grid*,int,int); // 0x140301BA0
void sub_0000000140301530(char*,long long); // 0x140301530
void sub_0000000140301540(U64*,U64); // 0x140301540
void sub_0000000140301620(Grid*,U64); // 0x140301620
void sub_0000000140301870(Grid*,Vertex*,Rect*); // 0x140301870
// Actual completeparentflow specializes original vertex-line constants1/0/2 internally; all3moderninputs preserved, APIopaque.
void sub_0000000140306C90(Room*); // 0x140306C90
void sub_00000001402FB7D0(Room*); // 0x1402FB7D0
struct Object2FFB60;
void sub_00000001402FFB60(unsigned char,Object2FFB60*); // 0x1402FFB60
inline U64* Cell(Grid*g,long long x,long long y){return g->cells+(long long)g->rowOffsets[y]+x;}
inline Vertex** RoadHeads(Roads*r){return reinterpret_cast<Vertex**>(reinterpret_cast<char*>(r)+0xC0);}
// Full real source MarkRoads, dynamic road-head view avoids invented fixedarrayextent.
__forceinline void MarkRoads(Level*l,Room*r){auto info=l->roads;auto out=r->outdoor;Rect rect=r->coords;--rect.x;--rect.y;rect.width+=3;rect.height+=3;for(int i=0;i<info->count;++i){for(auto vertex=RoadHeads(info)[i];vertex;vertex=vertex->next){if(vertex->next)sub_0000000140301870(&out->road,vertex,&rect);}}}
__forceinline void GenerateDirtPath(Level*l,Room*r){sub_0000000140301BA0(&r->outdoor->road,r->coords.width+3,r->coords.height+3);MarkRoads(l,r);sub_0000000140306C90(r);}
// 0x140300B90
void DRLGOUTROOM_InitOutdoorRoomGrids(unsigned char version,Room*r){auto level=r->level;int id=level->id;unsigned char skip=ActNo(version,id);auto out=r->outdoor;auto def=reinterpret_cast<Def*>(sub_00000001402A06A0(version,id));int width=r->coords.width+1,height=r->coords.height+1;int sub1=(r->flags>>16)&3,sub2=(r->flags>>12)&15;U64 mask=0;sub_0000000140301BA0(&out->types,width,height);sub_0000000140301BA0(&out->walls,width,height);sub_0000000140301BA0(&out->floor,width,height);for(int y=0;y<8;++y)for(int x=0;x<8;++x)sub_0000000140301530(reinterpret_cast<char*>(Cell(&out->floor,x,y)),0x40002);if(!skip)GenerateDirtPath(level,r);sub_00000001402FB7D0(r);Context ctx;memset(&ctx,0,sizeof(ctx));ctx.room=r;ctx.outdoors[0]=out;ctx.walls[0]=&out->walls;ctx.floor=&out->floor;ctx.unknown50=nullptr;ctx.layers=1;if(sub1){ctx.index=def->waypoint;ctx.theme=0;ctx.picked=sub1;sub_00000001402FFB60(version,reinterpret_cast<Object2FFB60*>(&ctx));}if(sub2){ctx.index=def->shrine;ctx.theme=0;ctx.picked=sub2;sub_00000001402FFB60(version,reinterpret_cast<Object2FFB60*>(&ctx));}ctx.index=out->tileInfo;ctx.theme=out->theme;ctx.picked=out->picked;sub_00000001402FFB60(version,reinterpret_cast<Object2FFB60*>(&ctx));switch(level->type){case 16:mask=0x100;break;case 21:mask=0x120000;break;case 22:mask=0x100000;break;case 27:mask=0xA00000;break;case 28:mask=0x1600000;break;case 31:mask=level->id==117?0x600000:0;break;}for(int y=0;y<height;++y)for(int x=0;x<width;++x)if(!(*Cell(&out->floor,x,y)&0x3F0FF80ull))sub_0000000140301540(Cell(&out->floor,x,y),mask);sub_0000000140301620(&out->walls,4);sub_0000000140301620(&out->floor,4);}
