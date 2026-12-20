#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Path{unsigned short z,x,z4,y;char a[8];int staticX,staticY;};
struct D2UnitStrc{int type;char a4[0x34];Path*path;char a40[0xE4];unsigned flags;char a128[0x95];unsigned char version;};
struct Record_1401B7560{char a[0x140];short missile;char b[0x4E];int calc;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct Unit;
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"verified actual descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct Tables{char a[0x1160];int count;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs established16B dataset slots and missile-count projection.
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
__forceinline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
// Complete primary SkillsMon.cpp170 FireVolley; actual current initializer70=7 replaces classic callback pointer locally. All APIs known source roles and opaque.
// 0x1401C4260
int sub_00000001401C4260(D2UnitStrc*u,int id,int level){auto version=Version(u);auto row=sub_000000014006CD90(version,id);if(!row)return 0;const int missile=row->missile;if(missile<0||missile>=GetTables(version)->count)return 0;if(u)u->flags|=0x40;const int count=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),row->calc,id,level);D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=0x21;p.owner=u;p.x=X(u);p.y=Y(u);p.level=level;p.missile=missile;p.initializer=7;if(!sub_00000001401B7730(reinterpret_cast<Unit*>(u),&p.targetX,&p.targetY))return 0;for(int i=0;i<count;++i){p.initArg=i;sub_00000001401316E0(&p,0);}return 1;}

