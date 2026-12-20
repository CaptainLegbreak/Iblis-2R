#include "D2Assert.h"
struct Path{unsigned short fracX,x,fracY,y;};struct StaticPath{char prefix[0x10];int x,y;};
struct D2UnitStrc{int type,cls,id,mode;char p10[0x28];union{Path*path;StaticPath*staticPath;};char p40[0x1C];int currentFrame,previousFrame;};
struct Clock{char prefix[0x68];unsigned castId;};
extern Clock*g_Clock; // 0x0000000141E11688
D2UnitStrc*sub_0000000140132810(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x0000000140132810
inline int CastId(){auto p=g_Clock;if(!p)return -1;unsigned old=p->castId;unsigned next=old==0x7FFFFFFE?1:old+1;p->castId=next;return static_cast<int>(next);}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
// Full primaryMonUnique1083 OverlayAtPath; fullUnits1705 frame assertion retained.
// Modern local crossing-frame predicate (previous60/current5C) replaces classic equality; real clock castID and nine-slot owner request preserved.
// 0x00000001401AA7D0
void sub_00000001401AA7D0(D2UnitStrc*u,int state,int flag){D2_ASSERT(u);if(u->mode)return;if((u->previousFrame&~255)>=0x400||(u->currentFrame&~255)<0x400)return;int cast=CastId();sub_0000000140132810(u,0x2A,X(u),Y(u),0,1,cast,0,0);}
