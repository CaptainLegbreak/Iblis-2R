#include "D2Assert.h"
extern "C" void* __cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct DynamicPath{unsigned short u0,x,u4,y;};struct StaticPath{char a[0x10];int x,y;};
struct Motion{unsigned flags;int ax,ay,az,bx,by,bz;};struct Gfx{char a[0x448];Motion*motion;};
struct Skill;struct Skills{Skill*first;void*left;void*right;Skill*used;};
struct D2UnitStrc{int type,cls,id,mode;void*data;char a18[0x20];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char a40[0xC];unsigned frame,frameCopy;char a54[0x10];int frameCount;char a68[0x10];Gfx*gfx;char a80[8];void*stats;char a90[0x70];Skills*skills;char a108[0x1C];unsigned flags;int a128,owner;char a130[0x8D];unsigned char version;};
struct Record_1401B7560{short id;char a2[0x22];unsigned flags;char a28[0xE];unsigned char seqInput;char a37[0x4D];int auraRange;char a88[0xB8];short missileA,missileB;char a144[0x28];int calc[3];char a178[0x44];int paramTwo;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
int sub_00000001401B7730(D2UnitStrc*,int*,int*); // 0x00000001401B7730
// iblis: differs same proved actual Unit prefix as canonical target-position helper.
struct Tables{char a[0x2D0];int stateCount;char a2D4[0xE8C];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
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
int sub_0000000140200DF0(D2UnitStrc*,int); // 0x0000000140200DF0
// iblis: differs same actual Unit prefix as canonical Unit.
int sub_0000000140200F70(D2UnitStrc*,int,int); // 0x0000000140200F70
int SKILLS_ScatterRequestsAroundTarget(D2UnitStrc*,int,int,int,int,int,int); // 0x00000001401BC2C0
// Complete primary Client/Skills.cpp2220 establishes ordinary local scatter role; modern seventh ownerGUID independently corroborated by this exact argument flow. Body remains opaque, all seven inputs retained.
// Complete primary SkillDesc_004E1FF0.cpp1143.
// 0x0000000140201110
int SKILLDESC_CltDoMissileRows(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;if(u)u->flags|=0x40;const int missile=sub_0000000140200DF0(u,id);if(missile<0)return 0;const int count=sub_0000000140200F70(u,id,level);if(count<=0)return 0;const int rows=sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->auraRange,id,level);SKILLS_ScatterRequestsAroundTarget(u,missile,count,rows,id,level,Owner(u));return 1;}
