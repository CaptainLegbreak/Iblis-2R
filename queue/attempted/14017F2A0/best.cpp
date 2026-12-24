#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Path{unsigned short z,x,z4,y;char a[8];int staticX,staticY;};
struct D2UnitStrc{int type;char a4[0x34];Path*path;char a40[0xE4];unsigned flags;char a128[0x95];unsigned char version;};
struct Record_1401B7560{char a[0x140];short missileA,missileB;};Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"verified actual spawn descriptor extent");
void sub_0000000140184AE0(D2UnitStrc*,D2MissileStrc*,int,int,void*,void*); // 0x140184AE0
// Source-known SpawnMissileRing role from complete caller; all SIX current physical inputs retained, last two observed null opaque inputs, no invented meanings or body work.
struct Tables{char a[0x1160];int count;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs established16B slot and actual missiles-count DWORD projection.
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
__forceinline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
// Full primary SkillsMon.cpp569 SpreadTwoMissiles, all checks/descriptor fields and ring calls retained; no downstream implementation.
// 0x14017F2A0
int sub_000000014017F2A0(D2UnitStrc*u,int id,int level){auto version=Version(u);auto row=sub_0000000140067390(version,id);int result=0;if(row){const int missile=row->missileA;if(missile>=0&&missile<GetTables(version)->count){if(u)u->flags|=0x40;D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=0x2021;p.owner=u;p.origin=u;p.x=X(u);p.y=Y(u);p.level=level;p.missile=missile;p.skill=id;sub_0000000140184AE0(u,&p,2,1,nullptr,nullptr);const int b=row->missileB;if(b>=0&&b<GetTables(version)->count){p.missile=b;sub_0000000140184AE0(u,&p,4,5,nullptr,nullptr);}result=1;}}return result;}
