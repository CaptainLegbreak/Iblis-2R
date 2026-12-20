#include "D2Assert.h"
struct Seed{unsigned low,high;};struct DynamicPath{unsigned short z,x,z4,y;};struct StaticPath{char a[0x10];int x,y;};
struct D2UnitStrc{int type;char a4[0x24];Seed seed;char a30[8];union{DynamicPath*path;StaticPath*staticPath;};};
struct Unit;
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
D2UnitStrc*sub_0000000140132930(D2UnitStrc*,int,int,int,int,int,int,int,int,int); // 0x140132930
// Source-known complete Client/UNIT/Missile2639 OffsetRequest role from full parent/source. All TEN physical slots preserved; modern extraInput before original final Range0, no unused-slot/body claims.
__forceinline unsigned Random(Seed*s){const unsigned long long v=static_cast<unsigned long long>(s->high)+static_cast<unsigned long long>(s->low)*0x6AC690C5u;s->high=static_cast<unsigned>(v>>32);s->low=static_cast<unsigned>(v);return static_cast<unsigned>(v);}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return Random(s)%max;return Random(s)&(max-1);}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
__forceinline int Squared(int x1,int y1,int x2,int y2){int dx=x2-x1,dy=y2-y1;return dx*dx+dy*dy;}
// non-original centerX value snapshot after the known non-retaining coordinate output API; retains its real geometric meaning across subsequent opaque requests.
// Full primary Skills.cpp2220 ScatterRequestsAroundTarget +literal Seed InitLowSeed Unknown00650D70.cpp88 (high666), Path.cpp1980 squared distance. ExactDo5 parent independently corroborates actual seven inputs. Source-known ordinary APIs remain opaque.
// 0x1401BC2C0
int SKILLS_ScatterRequestsAroundTarget(D2UnitStrc*u,int missile,int count,int range,int id,int level,int extra){int tx,ty;if(!sub_00000001401B7730(reinterpret_cast<Unit*>(u),&tx,&ty))return 0;D2_ASSERT(u);const int centerX=tx;auto seed=&u->seed;seed->low=static_cast<unsigned>(centerX);seed->high=666;for(int i=0;i<count;++i){const int x=Limited(seed,2*range)-range+centerX;const int y=Limited(seed,2*range)-range+ty;if(Squared(X(u),Y(u),x,y)>=4)sub_0000000140132930(u,missile,0,0,x,y,id,level,extra,0);}return 1;}

