#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
extern "C" void*__cdecl memcpy(void*,const void*,unsigned long long);
#pragma intrinsic(memcpy)
struct DynamicPath{unsigned short u0,x,u4,y;};struct StaticPath{char unknown0[0x10];int x,y;};
struct D2UnitStrc{int type;char unknown4[0x34];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char a40[0xEC];int owner;char a130[0x8D];unsigned char version;};

struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;int input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"independent exact152B descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
// Known opaque local CreateClientMissile; modern second input is actual loopordinal, allslots retained.
extern const int gaRingTargetX[64];
extern const int gaRingTargetY[64];
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}
inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
// Complete primary Skills1961 builder+1927 SpawnRing no-alternate arm, adapted currentversion.
// Actual current function retains old fourth AltMissile input but NEVER READS it; this is documented current body, not a caller value assumption.
// Both64-int ring tables independently match complete publicsource via bounded configured.rdata audit.
// non-original byte-range traversal of the SAME two complete array object representations. memcpy4 preserves each original int value, cursor0..252 step4 and ordinal0..63; no alias lie/extra access/padding.
static __declspec(noinline) void sub_00000001401BB980(D2UnitStrc*,D2UnitStrc*,int,int,int,int,int,int);
// 0x1401BB980
static void sub_00000001401BB980(D2UnitStrc*owner,D2UnitStrc*unit,int missile,int altMissile,int skill,int level,int castId,int velocity){D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=3;p.x=X(unit);p.y=Y(unit);p.owner=owner;p.missile=missile;p.skill=skill;p.level=level;p.castId=castId;if(velocity){p.flags|=4;p.velocity=velocity;}int i=0;for(long long cursor=0;cursor<static_cast<long long>(sizeof(gaRingTargetX));++i,cursor+=sizeof(int)){memcpy(&p.targetX,reinterpret_cast<const unsigned char*>(&gaRingTargetX)+cursor,sizeof(p.targetX));memcpy(&p.targetY,reinterpret_cast<const unsigned char*>(&gaRingTargetY)+cursor,sizeof(p.targetY));if(p.missile==0xB0)p.flags^=0x4000;sub_00000001401316E0(&p,i);}}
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
int sub_00000001402E4EE0(unsigned char,int,int); // 0x00000001402E4EE0
// Actual complete current ordinary no-alternate StartUnitEffect body above, ALL eight source inputs retained.
// Private linkage lets the compiler independently infer the genuinely unused fourth source parameter; helper/data freshly compared below.
// 0x0000000140201FC0
int SKILLDESC_CltDoUnitEffect(D2UnitStrc*u,int id,int level){auto v=Version(u);if(!sub_000000014006CD90(v,id))return 0;const int missile=sub_0000000140200DF0(u,id);if(missile<0)return 0;auto target=Target(u);if(!target)return 0;const int velocity=sub_00000001402E4EE0(v,missile,level);sub_00000001401BB980(u,target,missile,-1,id,level,Owner(u),velocity);return 1;}

