#include "D2Assert.h"
// Complete Path.cpp1030..1170 +IsTargetDestinationAllowed468 +CheckPathInRoom249. Modern footprint input/cache tail explicitly labelled.
struct Path;struct Unit;
struct Point{unsigned short x,y;};
struct Entry{Point pos;int value4,tick,valueC,value10,value14,value18,value1C,value20,value24,ownerId;};
struct Controller{Entry entries[8];int index;bool active;};
static_assert(sizeof(Entry)==44,"actual matched2A9C50 entry");
struct Settings{char p0[12];int state;};
extern Settings*g_Settings; // 0x0000000141D22448
struct Level{char p0[0x1f8];int id;};struct DrlgRoom{char p0[0x90];Level*level;};
struct Coord{int x,y,w,h;};struct Room{char p0[0x18];DrlgRoom*drlg;char p20[0x60];Coord coord;};
#pragma pack(push,1)
struct Path{unsigned short fracX,x,fracY,y;int value8,valueC;Point target,previous,final;int value1C;Room*room,*nextRoom;int index,count;char p38[8];Unit*unit;unsigned flags;int stepCounter,type,oldType,size,pattern,blockMask,moveMask;unsigned short collided;char p6a[6];Unit*targetUnit;char p78[0x40];int valueB8;unsigned char pBC,maxDist,minScore,steps;char pC0[8];Point points[78];char p200[0x181];unsigned char cached;char p382[6];Controller*controller;};
#pragma pack(pop)
static_assert(__builtin_offsetof(Path,points)==0xc8&&__builtin_offsetof(Path,controller)==0x388,"actual path prefix/cache pointer");
struct StaticPath{char p0[0x10];int x,y;};
struct Unit{int type,cls;char p8[0x30];union{Path*path;StaticPath*fixed;};char p40[0xe4];unsigned flags;char p128[0x50];int cachedType,cachedClass,sizeX,sizeY;char p188[0x35];unsigned char version;};
struct Info{Point start,target;Room*startRoom,*targetRoom;int unused;unsigned char updated;int maxDist;unsigned char minScore;int type,size,pattern,mask;Path*path;};
static_assert(sizeof(Info)==64,"natural source PathInfo64");
struct MonRecord{char p0[0x3d];unsigned char flags;};
MonRecord*MonStats(unsigned char,int); // 0x00000001400670E0
int Missile(Path*,Unit*); // 0x0000000140223FB0
unsigned char UpdateTarget(Info*); // 0x00000001402241A0
Room*GetRoomAt(Room*,int,int); // 0x0000000140255D60
int RemoveFootprint(Unit*,int); // 0x0000000140223CB0
void AddFootprint(Unit*); // 0x0000000140223A00
int SizeX(Unit*); // 0x0000000140237600
int SizeY(Unit*); // 0x00000001402376B0
int Collision(Room*,int,int,int,int); // 0x0000000140264150
int Prepare(Info*); // 0x0000000140223750
int Velocity(Path*,int,int); // 0x0000000140244E60
void SaveHistory(Path*); // 0x0000000140261EE0
using PathFunction=int(*)(Info*);
extern PathFunction const gpfnPathFunctions[]; // 0x000000014163C290
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->x;}return u->path?u->path->x:0;}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->y;}return u->path?u->path->y:0;}
__forceinline int CachedSizeX(Unit*u){if(u->cachedType!=u->type||u->cachedClass!=u->cls){u->cachedType=u->type;u->cachedClass=u->cls;u->sizeX=SizeX(u);u->sizeY=SizeY(u);}return u->sizeX;}
__forceinline bool Town(Room*r){switch(r->drlg->level->id){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
__forceinline bool Allowed(Info*i,Unit*u){if(!u||u->type!=1)return true;auto row=MonStats(u->version,u->cls);if(row&&((row->flags&1)||(row->flags&4)||(u->flags>>31)))return true;auto room=i->targetRoom;if(!room){auto half=GetRoomAt(i->startRoom,i->start.x+(i->target.x-i->start.x)/2,i->start.y+(i->target.y-i->start.y)/2);room=GetRoomAt(half,i->target.x,i->target.y);}return !room||!Town(room);}
__forceinline void CheckRoom(Path*p){p->flags&=~1u;auto room=p->room;for(int i=0;i<p->count;++i){auto point=p->points[i];if(!room||point.x<room->coord.x||point.x>=room->coord.x+room->coord.w||point.y<room->coord.y||point.y>=room->coord.y+room->coord.h){p->flags|=1;return;}}}
// Modern cache failure stamp; full Entry/Controller layout independently matched2A9C50, same actual index/active contracts.
__forceinline void StampFailure(Path*p,Unit*u){if(u&&u->type==0&&(p->flags&0x10)){auto c=p->controller;if(c&&c->active&&!c->entries[c->index].valueC)c->entries[c->index].valueC=g_Settings->state;}}
// 0x0000000140224420
int PATH_CalculatePath(Path*p,Unit*u,int allowTown,int footprints){if(!p)return 0;D2_ASSERT(p->unit==u);int initialType=p->type;if(p->flags&0x40000)return Missile(p,u);p->collided=0;auto target=p->targetUnit;if(target&&(!X(target)||!Y(target)))return 0;Info info;Point start{p->x,p->y};info.start=start;if(start.x||start.y){info.size=p->size;info.pattern=p->pattern;info.path=p;info.mask=p->moveMask;info.maxDist=p->maxDist;info.minScore=p->minScore;info.updated=UpdateTarget(&info);if(p->target.x||p->target.y){info.target=p->target;if(info.start.x!=info.target.x||info.start.y!=info.target.y){int dx=info.target.x-info.start.x,dy=info.target.y-info.start.y;if(dx<=100&&-dx<=100&&dy<=100&&-dy<=100){info.startRoom=p->room;info.targetRoom=GetRoomAt(info.startRoom,info.target.x,info.target.y);if(info.startRoom&&(initialType==17||info.targetRoom)&&(Allowed(&info,u)||allowTown)){info.type=p->type;auto pathTarget=p->targetUnit;int removed=0;if(footprints){RemoveFootprint(u,0);if(pathTarget&&CachedSizeX(pathTarget)&&(p->flags&0x800))removed=RemoveFootprint(pathTarget,0);}int update=1;if((p->flags&0x1000)&&Collision(info.startRoom,info.target.x,info.target.y,p->pattern,p->moveMask))update=Prepare(&info);p->final.x=info.target.x;p->index=0;p->final.y=info.target.y;p->count=0;int count=0;if(update){if(!(p->flags&0x10))p->valueB8=0;count=gpfnPathFunctions[info.type](&info);p->cached=0;}p->count=count;D2_ASSERT(info.start.x==start.x&&info.start.y==start.y);if(footprints){if(removed)AddFootprint(p->targetUnit);AddFootprint(u);}if(!p->count){p->flags&=~0x20u;return 0;}Velocity(p,1,1);if(p->index<p->count){CheckRoom(p);p->stepCounter=0;p->previous.x=p->target.x;p->previous.y=p->target.y;unsigned flags=p->flags;if(!(flags&0x10)&&!p->targetUnit){p->target.x=p->points[p->count-1].x;p->target.y=p->points[p->count-1].y;}if(p->count)p->flags=flags|0x20;else p->flags=flags&~0x20u;if(u&&u->type==0&&(p->flags&0x10))SaveHistory(p);return p->count;}}}}}}p->index=0;p->count=0;p->cached=0;p->flags&=~0x20u;StampFailure(p,p->unit);StampFailure(p,u);return 0;}
