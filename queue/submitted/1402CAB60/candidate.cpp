#include "D2Assert.h"
extern "C" int abs(int);
#pragma intrinsic(abs)
struct D2ActiveRoomStrc;struct DynamicPath{unsigned short a0,x,a4,y;};struct StaticPath{char a[0x10];int x,y;};
struct D2UnitStrc{int type,cls;char a8[0x30];union{DynamicPath*path;StaticPath*staticPath;};char a40[0x138];int cachedType,cachedClass,cachedX,cachedY;};
int sub_000000014027E550(D2UnitStrc*); // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc*); // 0x000000014027E600
extern const int g_000000014172D330[64]; // 0x000000014172D330
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return PathY(u->path);return 0;}}
inline int Size(D2UnitStrc*u){if(u->cachedType!=u->type||u->cachedClass!=u->cls){u->cachedClass=u->cls;u->cachedType=u->type;u->cachedX=sub_000000014027E550(u);u->cachedY=sub_000000014027E600(u);}return u->cachedX;}
// Complete primary Drlg.cpp368 UNITS_GetDistanceToOtherUnit algorithm, factored modern target XY/size inputs positively proved by exact2CACE0. Inferred local helper role, not an original four-formal classic name claim.
// Non-original standard abs spelling is value-equivalent to primary sign branches and matches the established native integer absolute primitive; full signed arithmetic retained.
// 0x00000001402CAB60
int sub_00000001402CAB60(D2UnitStrc*u,int x,int y,int targetSize){int dx=abs(x-X(u));int dy=abs(y-Y(u));int size=Size(u);if(dx<8&&dy<8&&size<4&&targetSize<4){int distance=g_000000014172D330[dx+8*dy];if(distance<0)return 0;if(size==3||targetSize==3)--distance;if(distance<0)distance=0;if(size<=1||targetSize<=1)++distance;return distance;}int difference=abs(size/2+targetSize/2);dx-=difference;dy-=difference;if(dx<0)dx=0;if(dy<0)dy=0;return dx>dy?dy+2*dx:dx+2*dy;}
