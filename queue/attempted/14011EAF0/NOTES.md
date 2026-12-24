
## 2r-lanes0406-esk (esk), 2026-12-24 03:44:34Z

# 14011EAF0 source-complete bounded negative, 0406

Complete permitted primary Client/UNIT/Missile.cpp5764..5838, Common/UNITS/Missile.cpp163/187 getters, Client Game1722 RNG and TU377/396 RNG, GfxUtil2159/2171 vectors all read. Fresh highpair whole flow and all ordinary API roles corroborated BEFOREclaim, separate terminal grant/ownJSON verified. No earlier target work/queue history.

Actual FOUR inputs(owner,unit,missile,radius); nullable version record query, optional ranged-id reroll, room guard, complete152-byte descriptor, four random bounded tries/disk rejection/collision, opaque two-input factory, ResetGfxMotion and exact fixedpoint vector updates. Modern castId12C->descriptor68 retained. All actual TWO retail unit-seed asserts remain. No unsupported extra coordinate Unit asserts; native has only the two seed sites. All opaque API inputs retained, specialized matched four-slot collision check corresponds classic pattern0 branch. No private helper parity or protected/network/loader body.

All initialized descriptor bytes152 preserved. Coordinates only consumed after both draws, queries and collision pass; request has fullzero then all primary fields. Four-try loop preserved. Natural Seed actual pack4 union view known exact127C60. Gfx78->Motion448 and vector offsets4/10 complete primary getter/method projections, no invented writes.

THREE substantive full source compiles:
1. Matched127C60 nullableType skill/level view +lowfirstUINT32 RNG:967raw/953normalized/native1006, extra frame pointer/GPR phase.
2. Literal COMPLETE Common skill/level getters +sourceVersion boundary, labelled equivalent full64 Game RNG/EARLYguard packet:988raw/974norm. EXACTnativeE8frame and every save/descriptor layout recovered. Remaining sourceblock/nullresult and RNGstore/divisor phases.
3. Literal ACTUAL TU377/396 UINT32 high-first seed implementation with full early guard:INERT988/974. Preferred final faithful source. No further grammar testing.

LCS remaining: nullable data return branches leading zero stores for Skill/Level; null CastId block placement; two RNG highword stores occur before divisor test vsnative late branch stores, divisor/counter registers; opaque ushort collision return compiled TEST AX vsnative MOVZX/TEST EAX. Rest of coordinate, room/collision/factory and motion instructions share actual complete algorithm; no false equality claim. No EQUAL/submission/equivalence filing.

Complete final preferred source follows (old tool best967 was an earlier faithful getter view, not an exact/adoption claim):
#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
#pragma pack(push,4)
union Seed{struct{unsigned low,high;};unsigned long long value;};
#pragma pack(pop)
struct MissileData{char p0[0xC];short skill,level;};
struct Path{unsigned short fractionX,x,fractionY,y;char p8[8];int staticX,staticY;};
struct Vector{int x,y,z;};
struct Motion{int p0;Vector a,b;};
struct Graphics{char p0[0x448];Motion*motion;};
struct D2UnitStrc{int type,cls,id,mode;MissileData*data;char p18[0x10];Seed seed;char p30[8];Path*path;char p40[0x38];Graphics*graphics;char p80[0xAC];unsigned castId;char p130[0x8D];unsigned char version;};
struct Record_1400DD730{char p0[0x40];short cltSub;char p42[0x3A];int cltParam[2];char p84[0x148];};
struct D2ActiveRoomStrc;
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
int sub_0000000140116E40(Seed*,int,int); // 0x0000000140116E40
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
D2ActiveRoomStrc*COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc*,int,int,int); // 0x00000001402AB0A0
void PARTICLE_ResetGfxMotion(D2UnitStrc*); // 0x00000001400C9BA0
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"complete modern request152");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x00000001401316E0
__forceinline Seed*GetSeed(D2UnitStrc*u){D2_ASSERT(u);return &u->seed;}
__forceinline unsigned Roll(Seed*s){const unsigned long long n=s->high+0x6AC690C5ull*s->low;s->high=unsigned(n>>32);s->low=unsigned(n);return unsigned(n);}
__forceinline unsigned Limited(Seed*s,int maximum){if(maximum<=0)return 0;if((maximum-1)&maximum)return unsigned(Roll(s))%unsigned(maximum);return unsigned(Roll(s)&unsigned(maximum-1));}
__forceinline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline int Skill(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
__forceinline int Level(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
__forceinline unsigned CastId(D2UnitStrc*u){return u?u->castId:~0u;}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
__forceinline Motion*GetMotion(D2UnitStrc*u){auto graphics=u->graphics;return graphics?graphics->motion:nullptr;}
__forceinline void SetA(D2UnitStrc*u,int x,int y,int z){auto m=GetMotion(u);if(m){m->a.x=x<<11;m->a.y=y<<11;m->a.z=z<<11;}}
__forceinline void SetB(D2UnitStrc*u,int x,int y,int z,int shift){auto m=GetMotion(u);if(m){if(shift){m->b.x=x<<11;m->b.y=y<<11;m->b.z=z<<11;}else{m->b.x=x;m->b.y=y;m->b.z=z;}}}
// Literal complete Missile.cpp377/396 UINT32 high-first RNG and early-guard Limited bodies; no invented arithmetic or seed side effect.
// Literal complete CommonMissile163/187 skill-level getters, replacing the different nullableType accessor view from another target.
// Complete permitted Client/UNIT/Missile.cpp5764..5838; exact127C60 descriptor/data/getter packet and full GfxUtil2159/2171 motion methods.
// All four actual incoming variables and both actual factory inputs retained. The source pattern0 call uses matched specialized four-input CheckMask2AB0A0, not a guessed omitted used input.
// Actual retail inventory has TWO Unit-seed assertions, both retained; no additional classic-only Unit coordinate asserts introduced.
// 0x000000014011EAF0
void MISSILE_SpawnMissileInRadius(D2UnitStrc*owner,D2UnitStrc*unit,int missile,int radius){
 unsigned char version=Version(unit);
 auto row=sub_00000001400DD730(version,missile);if(!row)return;
 if(!UNITS_GetRoom(unit))return;
 if(row->cltSub>missile){missile=sub_0000000140116E40(GetSeed(unit),missile,row->cltSub);row=sub_00000001400DD730(version,missile);if(!row)return;}
 D2MissileStrc request;memset(&request,0,sizeof(request));request.flags=1;request.owner=owner;request.missile=missile;request.skill=Skill(unit);request.level=Level(unit);request.castId=int(CastId(unit));
 const int square=radius*radius;int tries=0;
 while(tries<4){++tries;int x=int(Limited(GetSeed(unit),2*radius+1))-radius;int y=int(Limited(GetSeed(unit),2*radius+1))-radius;if(x*x+y*y>square)continue;x+=X(unit);y+=Y(unit);
 auto room=COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(unit),x,y);if(!room||sub_00000001402AB0A0(room,x,y,1))continue;
 request.x=x;request.y=y;auto child=static_cast<D2UnitStrc*>(sub_00000001401316E0(&request,0));if(child){PARTICLE_ResetGfxMotion(child);if(radius==6){SetA(child,0,0,2*row->cltParam[0]);SetB(child,0,0,2*-row->cltParam[1],1);}else{SetA(child,0,0,row->cltParam[0]);SetB(child,0,0,-row->cltParam[1],1);}return;}
 }
}
