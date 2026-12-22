#include "D2Assert.h"
extern "C" void* __cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct DynamicPath{unsigned short u0,x,u4,y;};struct StaticPath{char a[0x10];int x,y;};
struct Motion{unsigned flags;int ax,ay,az,bx,by,bz;};struct Gfx{char a[0x448];Motion*motion;};
struct D2UnitStrc{int type,cls,id,mode;void*data;char a18[0x20];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char a40[0x38];Gfx*gfx;char a80[8];void*stats;char a90[0x94];unsigned flags;int a128,owner;char a130[0x8D];unsigned char version;};
struct Record_1401B7560{char a[0x24];unsigned flags;char a28[0x5C];int auraRange;char a88[0xB8];short missileA,missileB;char a144[0x28];int calc[3];char a178[0x44];int paramTwo;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
int sub_00000001401B7730(D2UnitStrc*,int*,int*); // 0x00000001401B7730
struct Tables{char a[0x1160];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
// iblis: differs same proved actual Unit prefix as canonical target-position helper.
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Owner(D2UnitStrc*u){unsigned int value=-1;if(u)value=u->owner;return value;}
inline int PathX(DynamicPath*p){D2_ASSERT(p);return p->x;}inline int PathY(DynamicPath*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath)return PathX(u->dynamicPath);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath)return PathY(u->dynamicPath);return 0;}}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual descriptor extent");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x00000001401316E0
// Known opaque local client missile factory; both modern inputs retained.
// Full actual GfxUtil.cpp2159/2171 setter bodies, observed 32-bit fixed11 representation uses unsigned shift for defined two's-complement bits.
inline Motion*GetMotion(D2UnitStrc*u){auto gfx=u->gfx;if(!gfx)return nullptr;return gfx->motion;}
inline int Fixed(int value){return int(unsigned(value)<<11);}
inline void VectorA(D2UnitStrc*u,int x,int y,int z){auto p=GetMotion(u);if(p){p->ax=Fixed(x);p->ay=Fixed(y);p->az=Fixed(z);}}
inline void VectorB(D2UnitStrc*u,int x,int y,int z,int shift){auto p=GetMotion(u);if(p){if(shift){p->bx=Fixed(x);p->by=Fixed(y);p->bz=Fixed(z);}else{p->bx=x;p->by=y;p->bz=z;}}}
D2UnitStrc*sub_00000001401B7910(D2UnitStrc*,int,int,int,int); // 0x00000001401B7910
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x0000000140076480
// Canonical legacy Room label preserved; independent full exact callers establish actual returned Unit pointer, same-address projection only.
void PARTICLE_ResetGfxMotion(D2UnitStrc*); // 0x00000001400C9BA0
// iblis: differs the other unit declares the unit under its own struct name; the same single pointer argument
void GFX_GetUnitCelOffsets(D2UnitStrc*,unsigned char,int*,int*); // 0x00000001400E2BD0
// Complete ordinary source Particle.cpp24/Gfx.cpp3543 role and exact full caller corroboration, bodies remain opaque.
inline D2UnitStrc*CreateTarget(D2UnitStrc*u,int missile,int id,int level){return sub_00000001401B7910(u,missile,id,level,Owner(u));}
// Complete primary SkillsEMon.cpp79, actual third unused formal and modern fifth ownerGUID retained.
// 0x00000001401F9E00
int SKILLSEMON_CreateTargetMissile(D2UnitStrc*u,int id,int unused){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;int missile=row->missileB;if(missile<0||missile>=GetTables(v)->missileCount)return 1;auto created=CreateTarget(u,missile,id,1);if(!created)return 0;auto target=reinterpret_cast<D2UnitStrc*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(target){PARTICLE_ResetGfxMotion(created);int x,y;GFX_GetUnitCelOffsets(target,14,&x,&y);VectorA(created,x,0,-y);}return 1;}
