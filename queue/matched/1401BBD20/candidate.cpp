#include "D2Assert.h"
extern "C" void*memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct DynamicPath{unsigned short a0,x,a4,y;};struct StaticPath{char a[0x10];int x,y;};
struct D2UnitStrc{int type;char a4[0x34];union{DynamicPath*path;StaticPath*staticPath;};};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,tx,ty,gfx,velocity,skill,level,loops;char a48[0x20];int castId;char a6C[4];int init,arg,input9;char a7C[0x1C];};
struct Unit;struct Unit_140281A90;struct Mover_140225230;
// Not in the original source: noalias, for the callee below. It tells the compiler what the link knew from its body.
__declspec(noalias) int sub_0000000140180A70(Unit*,int*,int*); // 0x0000000140180A70
int sub_0000000140281A90(Unit_140281A90*,int,int); // 0x0000000140281A90
unsigned char sub_000000014023A290(D2UnitStrc*,int,int); // 0x000000014023A290
void sub_0000000140225230(Mover_140225230*,float); // 0x0000000140225230
void*sub_0000000140110210(D2MissileStrc*,int); // 0x0000000140110210
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return PathY(u->path);return 0;}}
inline DynamicPath*Path(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline void SetDirection(DynamicPath*p,const unsigned char& d){D2_ASSERT(d<64);sub_0000000140225230(reinterpret_cast<Mover_140225230*>(p),float(d));}
// Full primary SkillDesc_004E1FF0.cpp1530, exact1FC9A0 independently proves all four inputs.
// 0x00000001401BBD20
int sub_00000001401BBD20(D2UnitStrc*u,int id,int level,int missile){int tx,ty;if(!sub_0000000140180A70(reinterpret_cast<Unit*>(u),&tx,&ty))return 0;const int dx=tx-X(u);const int dy=ty-Y(u);int distance=sub_0000000140281A90(reinterpret_cast<Unit_140281A90*>(u),tx,ty);distance=distance>1?distance:1;const int x=X(u)+2*dx/distance;const int y=Y(u)+2*dy/distance;D2MissileStrc p;memset(&p,0,sizeof p);p.flags=3;p.missile=missile;p.level=level;p.owner=u;p.skill=id;p.x=x;p.y=y;p.tx=5*dx;p.ty=5*dy;auto result=static_cast<D2UnitStrc*>(sub_0000000140110210(&p,0));if(!result)return 0;SetDirection(Path(result),sub_000000014023A290(u,tx,ty));return 1;}
