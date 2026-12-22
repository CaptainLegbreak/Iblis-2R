#include "D2Assert.h"
struct DynamicPath{unsigned short u0,x,u4,y;};
struct StaticPath{char unknown0[0x10];int x,y;};
struct Vec3{int x,y,z;};struct Motion{int unknown0;Vec3 a,b;};
struct GfxData{char unknown0[0x448];Motion*motion;};
struct D2UnitStrc{int type;char unknown4[0x34];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char unknown40[0x28];unsigned short animSpeed;char unknown6A[0xE];GfxData*gfx;char unknown80[0xAC];int requestExtra;};
D2UnitStrc*sub_00000001401B7910(D2UnitStrc*,int,int,int,int); // 0x1401B7910
// iblis: differs full primary Missile4776 and actual current RAX uses prove returned Unit pointer (both results feed graphics-motion accessors); earlier void declaration only discarded result. Same five physical inputs retained, body opaque.
D2UnitStrc*sub_0000000140132740(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132740
struct Registry_14028B4C0;
Registry_14028B4C0* Events();   // 0x000000014028B4C0
void Notify(char*,D2UnitStrc*const*); // 0x1400780C0
// iblis: differs same established generic Events/Notify API as matched0E7A30/3C5CD0; actual payload here is one Unit pointer, not bool/stat struct.
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}
inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
// Actual signed DWORD/null-minus-one value helper, all physical input bits preserved.
inline int Extra(D2UnitStrc*u){if(!u)return -1;return u->requestExtra;}
// Complete primary CUnit984/Gfx2570 nullable graphics-motion accessors.
inline GfxData*Gfx(D2UnitStrc*u){if(!u)return nullptr;return u->gfx;}
inline Motion*GetMotion(D2UnitStrc*u){auto g=Gfx(u);if(g)return g->motion;return nullptr;}
// Source-constant specializations of actual GfxUtil2159/2171. Multiplication for the only bounded constants
// replaces source signed-negative leftshift (undefined in standard C++); identical fixedpoint values, no added operation.
inline void A(D2UnitStrc*u){auto m=GetMotion(u);if(m){m->a.x=0;m->a.y=0;m->a.z=0x15F9*2048;}}
inline void B(D2UnitStrc*u,int z){auto m=GetMotion(u);if(m){m->b.x=0;m->b.y=0;m->b.z=z*2048;}}
// Actual modern local animation update follows the primary Units1683 clamped16-bit value store:
// known Events signal+168 receives the observed Unit* value. Generic API stays opaque, no signal/network body work.
inline void Speed(D2UnitStrc*u,int speed){speed=speed>0?speed:0;u->animSpeed=static_cast<unsigned short>(speed<0x7FFF?speed:0x7FFF);auto signal=((char*)Events())+0x168;D2UnitStrc*value=u;Notify(signal,&value);}
// Full primary Missile.cpp4776, all three source inputs and every current opaque call slot retained.
// 0x1401C5740
int sub_00000001401C5740(D2UnitStrc*u,int skill,int level){auto missileA=sub_00000001401B7910(u,0x150,skill,level,Extra(u));auto missileB=sub_00000001401B7910(u,0x151,skill,level,Extra(u));auto requestA=sub_0000000140132740(u,0x14F,X(u),Y(u),skill,level,Extra(u),0,0);auto requestB=sub_0000000140132740(u,0x151,X(u),Y(u),skill,level,Extra(u),0,0);auto requestC=sub_0000000140132740(u,0x14E,X(u),Y(u),skill,level,Extra(u),0,0);auto requestD=sub_0000000140132740(u,0x14D,X(u),Y(u),skill,level,Extra(u),0,0);if(requestA)B(requestA,15);if(requestB)B(requestB,15);if(missileA){A(missileA);B(missileA,-25);}if(missileB){A(missileB);B(missileB,-25);}if(requestC){Speed(requestD,0x80);Speed(requestC,0x80);}return 1;}



