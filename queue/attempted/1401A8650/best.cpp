#include "D2Assert.h"
// Full Client/UNIT/MonUnique683 StateOverlayCross, validated effects9/2. Modern crossing-frame trigger independently matches1AA330 control.
struct D2DynamicPathStrc {unsigned short fracX,x,fracY,y;char gap8[8];int staticX,staticY;};
struct D2UnitStrc {int type,cls;unsigned id;int mode;char gap10[0x28];D2DynamicPathStrc*path;char gap40[0x1C];int frameCount,currentFrame;};
struct Settings_077F30 {char prefix[0x68];unsigned castCounter;};
extern Settings_077F30*g_0000000141E11688; // 0x141E11688
D2UnitStrc*sub_0000000140132740(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132740
void sub_000000014010F530(int,void*,void*,void*,bool); // 0x14010F530
inline int PathX(D2DynamicPathStrc*p){D2_ASSERT(p);return p->x;}
inline int PathY(D2DynamicPathStrc*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PathY(u->path);return 0;}}
// Actual current local cast-id generator: unsigned DWORD arithmetic preserves physical wrap without adding a range assumption.
inline int CastId(){auto settings=g_0000000141E11688;if(!settings)return -1;unsigned id=settings->castCounter;if(id==0x7FFFFFFEu)id=1;else ++id;settings->castCounter=id;return static_cast<int>(id);}
// 0x1401A8650
void sub_00000001401A8650(D2UnitStrc*u,int state,int active){if(!active)return;D2_ASSERT(u);if(u->mode)return;if((u->currentFrame&~0xFF)>=0x400||(u->frameCount&~0xFF)<0x400)return;const int x=X(u);const int y=Y(u);const int cast=CastId();
sub_0000000140132740(u,0x75,x,y,0,1,cast,0,0);
const int yPlus=y+1;const int xPlus=x+1;
sub_0000000140132740(u,0x75,xPlus,yPlus,0,1,cast,0,0);
active=y-1;
sub_0000000140132740(u,0x75,xPlus,active,0,1,cast,0,0);
const int xMinus=x-1;
sub_0000000140132740(u,0x75,xMinus,yPlus,0,1,cast,0,0);
sub_0000000140132740(u,0x75,xMinus,active,0,1,cast,0,0);
sub_0000000140132740(u,0x52,x,y,0,1,cast,0,0);
sub_0000000140132740(u,0x52,xPlus,yPlus,0,1,cast,0,0);
sub_0000000140132740(u,0x52,xPlus,active,0,1,cast,0,0);
sub_0000000140132740(u,0x52,xMinus,yPlus,0,1,cast,0,0);
sub_0000000140132740(u,0x52,xMinus,active,0,1,cast,0,0);
sub_000000014010F530(0x99A,u,nullptr,nullptr,false);}
