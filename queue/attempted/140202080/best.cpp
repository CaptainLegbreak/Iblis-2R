#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct DynamicPath{unsigned short u0,x,u4,y;};struct StaticPath{char unknown0[0x10];int x,y;};
struct D2UnitStrc{int type;char unknown4[0x34];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char a40[0xEC];int owner;char a130[0x8D];unsigned char version;};
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
struct Record_1401B7560{char a[0x84];int auraRange;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
int sub_0000000140200DF0(D2UnitStrc*,int); // 0x0000000140200DF0
// iblis: differs same actual Unit prefix view as canonical Unit.
int sub_0000000140200F70(D2UnitStrc*,int,int); // 0x0000000140200F70
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x0000000140076480
// Canonical legacy Room label preserved; independent exact callers prove returned actual Unit prefix, same pointer projection.
inline D2UnitStrc*Target(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));}
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;int input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"independent exact152B descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
// Known opaque local CreateClientMissile; modern second input is actual loopordinal, allslots retained.
extern const int gaRingTargetX[64];extern const int gaRingTargetY[64];
unsigned sub_000000014027D780(D2UnitStrc*); // 0x000000014027D780
// Source-known Common UNITS_GetInitSeed role replaces direct classic initSeed member.
// Full source Unknown_004F1430.cpp478+504, modern initializer enum2 and removed post-create SetTargetX.
inline void CreateRing(D2UnitStrc*u,int missile,int x,int y,int level,int count,unsigned seed,int id){unsigned low=seed,high=666;D2MissileStrc p;memset(&p,0,sizeof(p));p.x=x;p.y=y;p.owner=u;p.missile=missile;p.flags=3;p.skill=id;p.level=level;p.initializer=2;if(count>0){for(int i=0;i<64;i+=count){p.targetX=gaRingTargetX[i];p.targetY=gaRingTargetY[i];unsigned long long seed=high+0x6AC690C5ull*low;high=unsigned(seed>>32);low=unsigned(seed);p.initArg=low;sub_00000001401316E0(&p,0);}}}
// 0x0000000140202080
int SKILLS_CltMissileRing(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;const int missile=sub_0000000140200DF0(u,id);if(missile<0)return 0;auto target=Target(u);if(!target)return 0;int count=sub_0000000140200F70(u,id,level);if(count<=0)count=sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->auraRange,id,level);unsigned seed=sub_000000014027D780(u);const int x=X(target),y=Y(target);CreateRing(u,missile,x,y,level,count,seed,id);return 1;}
extern const int gaRingTargetY[64] = { // 0x000000014171C600
    0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
    30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
    0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
    -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2
};
extern const int gaRingTargetX[64] = { // 0x000000014171C2D0
    30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
    0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
    -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
    0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29
};





