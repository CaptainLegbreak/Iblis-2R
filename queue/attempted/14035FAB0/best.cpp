#include "D2Assert.h"
#include <string.h>
struct D2GameStrc;struct D2ActiveRoomStrc;struct D2DrlgStrc;struct D2UnitStrc;
#pragma pack(push,4)
union Seed{struct{unsigned low,high;};unsigned long long value;};
#pragma pack(pop)
struct Rect{int left,top,right,bottom;};
struct D2RoomCoordListStrc{Rect boxes[2];char p20[8];int index;};
struct WarpCoords{int x[9],y[9],count;};
struct Level{char p0[0x1F8];int id;char p1FC[0xC];WarpCoords warps;};
struct RoomEx{char p00[0x90];Level*level;};
struct Coords{int x,y,width,height,tileX,tileY,tileWidth,tileHeight;};
struct D2ActiveRoomStrc{char p00[0x18];RoomEx*roomEx;char p20[0x60];Coords coords;Seed seed;};
struct Act{char p00[0x70];D2DrlgStrc*drlg;};
struct D2GameStrc{char p00[0x106];unsigned char version;char p107[0x89];Act**acts;};
struct LevelRecord{char p00[0x1C];int warpDistance;};
// Actual64B from matched430680/submitted430750 and exact43F0B0; unknown32/34 untouched.
struct SpawnArgs_140430680{D2GameStrc*game;D2ActiveRoomStrc*room;D2RoomCoordListStrc*area;int id,mode,zero,x,y,search;unsigned short flags,unknown32;unsigned unknown34;void*extra=nullptr;};
static_assert(sizeof(SpawnArgs_140430680)==64,"actual spawn record");
unsigned char ActForLevel(unsigned char,int); // 0x00000001402593D0
D2ActiveRoomStrc*RoomAt(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
LevelRecord*LevelRow(unsigned char,int); // 0x000000014029FB60
D2ActiveRoomStrc*LevelEntry(unsigned char,D2DrlgStrc*,int,int,int*,int*); // 0x00000001402E5F60
D2RoomCoordListStrc*CoordList(RoomEx*,int,int); // 0x00000001402E72C0
D2UnitStrc*Spawn(SpawnArgs_140430680*); // 0x000000014042FF30
// Opaque LevelEntry initializes BOTH outputs -1 before all returns: full DrlgWarp.cpp522.
__forceinline void GetCoordinates(D2ActiveRoomStrc*r,Coords*c){D2_ASSERT(c);if(!r){memset(c,0,sizeof(*c));return;}memcpy(c,&r->coords,sizeof(*c));}
__forceinline void Bounds(D2ActiveRoomStrc*r,int*w,D2RoomCoordListStrc*a,int*x,int*y,int*h){if(!a){Coords c;GetCoordinates(r,&c);*x=c.x+1;*y=c.y+1;*w=c.width-1;*h=c.height-1;}else{Rect box=a->boxes[1];box.left*=5;box.top*=5;box.right*=5;box.bottom*=5;*x=box.left+1;*y=box.top+1;*w=box.right-*x;*h=box.bottom-*y;}}
__forceinline unsigned Random(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return(unsigned)n;}
__forceinline unsigned Limited(Seed*s,int maximum){if(maximum<=0)return 0;if((maximum-1)&maximum)return Random(s)%maximum;return Random(s)&(maximum-1);}
__forceinline int LevelId(D2ActiveRoomStrc*r){return r->roomEx->level->id;}
__forceinline WarpCoords*Warps(D2ActiveRoomStrc*r){D2_ASSERT(r);return &r->roomEx->level->warps;}
__forceinline D2ActiveRoomStrc*FindSpawn(D2GameStrc*g,int level,int*x,int*y){auto a=g->acts[ActForLevel(g->version,level)];D2_ASSERT(a);return LevelEntry(g->version,a->drlg,level,11,x,y);}
__forceinline int NearWarp(D2GameStrc*g,int x,int y,D2ActiveRoomStrc*r){if(!r)return 0;int level=LevelId(r);if(!level)return 0;auto warps=Warps(r);if(!warps)return 0;int distance=LevelRow(g->version,level)->warpDistance;for(int i=0;i<warps->count;++i){int dx=x-warps->x[i],dy=y-warps->y[i];if(dy*dy+dx*dx<distance)return 1;}int sx,sy;FindSpawn(g,level,&sx,&sy);if(sx>0&&sy>0){sx*=5;sy*=5;int dx=x-sx,dy=y-sy;if(dy*dy+dx*dx<distance)return 1;}return 0;}
__forceinline int CoordIndex(D2ActiveRoomStrc*r,int x,int y){r=RoomAt(r,x,y);if(!r)return -1;auto a=CoordList(r->roomEx,x/5,y/5);return a?a->index:-1;}
// Preserve the two distinct full primary source wrapper interfaces rather than factoring their record lifetimes.
__forceinline D2UnitStrc*SpawnInCoordList(D2GameStrc*g,D2ActiveRoomStrc*r,D2RoomCoordListStrc*a,int x,int y,int id,int mode,int search,unsigned short flags){SpawnArgs_140430680 p;p.id=id;p.mode=mode;p.zero=0;p.room=r;p.game=g;p.search=search;p.area=a;p.flags=flags;p.x=x;p.y=y;return Spawn(&p);}
__forceinline D2UnitStrc*SpawnBasic(D2GameStrc*g,D2ActiveRoomStrc*r,int x,int y,int id,int mode,int search,unsigned short flags){SpawnArgs_140430680 p;p.id=id;p.mode=mode;p.zero=0;p.room=r;p.game=g;p.search=search;p.area=nullptr;p.flags=flags;p.x=x;p.y=y;return Spawn(&p);}
// 0x000000014035FAB0
int MONSTERREGION_FindSpawnLocation(D2GameStrc*game,D2ActiveRoomStrc*room,D2RoomCoordListStrc*area,int id,int*outX,int*outY,int avoidWarps){
 int x,y,width,height;Bounds(room,&width,area,&x,&y,&height);
 int hasArea=0,index=0;if(area){index=area->index;hasArea=1;}
 Seed*seed=room?&room->seed:nullptr;
 for(int attempt=0;attempt<20;++attempt){int px=Limited(seed,width)+x;int py=Limited(seed,height)+y;if(avoidWarps&&NearWarp(game,px,py,room))continue;D2UnitStrc*monster;if(hasArea){if(CoordIndex(room,px,py)!=index)continue;monster=SpawnInCoordList(game,room,area,px,py,id,1,-1,1);}else monster=SpawnBasic(game,room,px,py,id,1,-1,1);if(monster){*outX=px;*outY=py;return 1;}}
 return 0;
}
