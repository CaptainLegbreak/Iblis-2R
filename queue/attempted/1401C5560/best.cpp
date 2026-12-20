#include "D2Assert.h"
extern "C" void* __cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct DynamicPath{unsigned short u0,x,u4,y;};struct StaticPath{char a[0x10];int x,y;};
struct D2UnitStrc{int type,cls,id,mode;void*data;char a18[0x20];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char a40[0x48];void*stats;char a90[0x94];unsigned flags;int a128,owner;char a130[0x8D];unsigned char version;};
struct Record_1401B7560{char a[0x24];unsigned flags;char a28[0x5C];int auraRange;char a88[0xB8];short missileA,missileB;char a144[0x78];int paramTwo;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
int sub_00000001401B7730(D2UnitStrc*,int*,int*); // 0x00000001401B7730
// iblis: differs same proved actual Unit prefix as canonical target-position helper.
struct Tables{char a[0x1160];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual descriptor extent");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x00000001401316E0
// Known opaque local client missile factory; both modern inputs retained.
// Actual primary Common/UNITS/Missile.cpp303/312, short stream fields4/6.
inline void SetStreamMissile(D2UnitStrc*u,int value){if(u&&u->type==3){auto p=static_cast<short*>(u->data);if(p)p[2]=static_cast<short>(value);}}
inline void SetStreamRange(D2UnitStrc*u,int value){if(u&&u->type==3){auto p=static_cast<short*>(u->data);if(p)p[3]=static_cast<short>(value);}}
// Complete primary SkillsMon.cpp648, dataset projection and modern152B request only.
// 0x00000001401C5560
int SKILLSMON_StreamAtTarget(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;const int missile=row->missileB;if(missile<0||missile>=GetTables(v)->missileCount)return 0;int x,y;if(!sub_00000001401B7730(u,&x,&y))return 0;if(u)u->flags|=0x40;const int range=sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->auraRange,id,level);D2MissileStrc p;memset(&p,0,sizeof(p));p.x=x;p.flags=1;p.owner=u;p.y=y;p.skill=id;p.level=level;p.missile=191;auto created=static_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(!created)return 0;SetStreamMissile(created,missile);SetStreamRange(created,range);return 1;}
