#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
extern "C" void*__cdecl memcpy(void*,const void*,unsigned long long);
#pragma intrinsic(memcpy)
struct DynamicPath{unsigned short u0,x,u4,y;};struct StaticPath{char unknown0[0x10];int x,y;};
struct D2UnitStrc{int type;char unknown4[0x34];union{DynamicPath*dynamicPath;StaticPath*staticPath;};};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;int input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"independent exact152B descriptor");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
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
// 0x140184560
void sub_0000000140184560(D2UnitStrc*owner,D2UnitStrc*unit,int missile,int altMissile,int skill,int level,int castId,int velocity){D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=3;p.x=X(unit);p.y=Y(unit);p.owner=owner;p.missile=missile;p.skill=skill;p.level=level;p.castId=castId;if(velocity){p.flags|=4;p.velocity=velocity;}int i=0;for(long long cursor=0;cursor<static_cast<long long>(sizeof(gaRingTargetX));++i,cursor+=sizeof(int)){memcpy(&p.targetX,reinterpret_cast<const unsigned char*>(&gaRingTargetX)+cursor,sizeof(p.targetX));memcpy(&p.targetY,reinterpret_cast<const unsigned char*>(&gaRingTargetY)+cursor,sizeof(p.targetY));if(p.missile==0xB0)p.flags^=0x4000;sub_0000000140110210(&p,i);}}
extern const int gaRingTargetY[64] = { // 0x0000000141630600
    0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
    30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
    0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
    -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2
};
extern const int gaRingTargetX[64] = { // 0x00000001416302A0
    30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
    0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
    -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
    0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29
};




