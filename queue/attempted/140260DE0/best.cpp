#include "D2Assert.h"
extern "C" int abs(int);
#pragma intrinsic(abs)
// PATH_Knockback_Server, fullprimaryPathMisc580 and validated source table ordinal8.
struct Point{unsigned short x,y;};struct Unit;struct Room;
struct Path{unsigned short fracX,x,fracY,y;char gap8[8];unsigned short targetX,targetY;char gap14[0xC];Room*room;char gap28[8];int index,count;char gap38[0x24];int pattern;char gap60[4];unsigned mask;char gap68[8];Unit*target;char gap78[0x44];unsigned char distance;char gapBD[0xB];Point first;};
struct StaticPath{char gap[0x10];int x,y;};
struct Unit{unsigned type;char gap4[0x34];union{Path*dynamic;StaticPath*fixed;};};
struct Info{Point start,target;char gap8[0x30];Path*path;};
// Source-known collision raytrace operation expanded into actualseven physical fields in the modern caller.
int sub_00000001402641F0(Room*,int,int,unsigned short*,unsigned short*,int,unsigned); // 0x00000001402641F0
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}
inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int DynamicX(Path*p){if(p)return PathX(p);return 0;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->x;}return DynamicX(u->dynamic);}
inline int DynamicY(Path*p){if(p)return PathY(p);return 0;}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->y;}return DynamicY(u->dynamic);}
inline Unit*Target(Path*p){if(!p)return nullptr;return p->target;}
inline int Scale(int scale,int delta,int maximum){int value=scale;value*=delta;return value/maximum;}
// Non-original standardabs spelling of the same bounded coordinate differences; validated source-equivalent native form in2A8950.
#define D2_ABS(x) abs(x)
#define D2_MAX(a,b) (((a)>(b))?(a):(b))
inline int RayTrace(Point from,Point*dest,Path*p){return sub_00000001402641F0(p->room,from.x,from.y,&dest->x,&dest->y,p->pattern,p->mask);}
inline void SetTarget(Path*p,unsigned short x,unsigned short y){if(p){p->targetX=x;p->targetY=y;p->target=nullptr;}}
// 0x0000000140260DE0
int sub_0000000140260DE0(Info*info){
 Path*path=info->path;int dx=0,dy=0;const int half=(path->distance>>1)+1;Point final;
 if(Target(path)){
  final=info->start;
  const int x=X(Target(path)),y=Y(Target(path));
  dx=info->start.x-x;dy=info->start.y-y;
  if(const int maximum=D2_MAX(D2_ABS(dx),D2_ABS(dy))){dx=Scale(half,dx,maximum);dy=Scale(half,dy,maximum);}
  final.x+=dx;final.y+=dy;
 }else final=info->target;
 path->first=final;
 RayTrace(info->start,&final,path);
 // non-original: retain exactly the two actual SetTarget inputs for the following comparison.
 const unsigned short resultX=final.x,resultY=final.y;
 SetTarget(path,resultX,resultY);
 if(resultX==info->start.x&&resultY==info->start.y)return 0;
 path->first=final;path->count=1;return path->count;
}
