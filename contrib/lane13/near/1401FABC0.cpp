#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Point{int x,y;};struct Path{unsigned short fx,x,fy,y;char a8[8];int sx,sy;};
struct MissileData{char a[8];short activate;char aA[6];short totalFrames;char a12[0x1E];Point target;};
// Partial actual current missile-data prefix only, activate8/total10/target30 independently consumed; not a full extent claim.
struct Vector{int x,y,z;};struct Motion{unsigned flags;Vector a;};struct Gfx{char a[0x448];Motion*motion;};
struct Stats{char a[0x1C];int flags;};struct Skill{char a[0x24];int p1;};struct SkillList{char a[0x18];Skill*used;};
struct D2UnitStrc{int type,cls,id,mode;MissileData*data;char a18[0x20];Path*path;char a40[0xC];unsigned frame,frameCopy,seqSpeed;int counter,current,previous,frameCount;unsigned short speed;char a6A[0xE];Gfx*gfx;void*a80;Stats*stats;char a90[0x70];SkillList*skills;char a108[0x1C];unsigned flags;int a128,owner;char a130[0x8D];unsigned char version;};
struct Record_1401B7560{char a[0x16C];int clientCalc;char a170[0x20];int calc[2];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Type(D2UnitStrc*u){if(!u)return 6;return u->type;}
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
inline Skill*Used(D2UnitStrc*u){D2_ASSERT(u);auto s=u->skills;if(!s)return nullptr;return s->used;}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->sx;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->sy;default:if(u->path)return PathY(u->path);return 0;}}
struct Tables{char a[0x2D0];int stateCount;char a2D4[0xE8C];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
struct Clock{char a[8];unsigned ticks;};extern Clock*clock; // 0x0000000141E11688
// iblis: differs actual clock pointer projection of the proven DWORD gameplay tick8; no other fields/extent claimed.
void sub_000000014029D1C0(void*,int,int); // 0x000000014029D1C0
void*sub_00000001401BFEB0(D2UnitStrc*,int,int); // 0x00000001401BFEB0
// iblis: differs complete primary SkillDesc399 proves actual three-input local random-missile creator; current caller passes RCX/EDX/R8 and consumes RAX Unit pointer. Earlier zero-formal declaration was incomplete.
struct sub_00000001401CD710_Unit;
void sub_00000001400C9BA0(sub_00000001401CD710_Unit*); // 0x00000001400C9BA0
inline Gfx*GetGfxData(D2UnitStrc*u){return u->gfx;if(!u)return nullptr;} inline Motion*GetMotion(D2UnitStrc*u){auto gfx=GetGfxData(u);if(gfx)return gfx->motion;return nullptr;}
inline void SetVector(D2UnitStrc*u,int x,int y,int z){auto m=GetMotion(u);if(m){m->a=Vector{x<<11,y<<11,z<<11};}}
inline void SetFlag(D2UnitStrc*u){auto m=GetMotion(u);if(m)m->flags|=0x20;}
// Full primary SkillsMon1049, GfxUtil2159/538; ordinary opaque reset/random-missile/state APIs, no downstream body work.
// 0x00000001401FABC0
int SKILLSMON_TimedMissile(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;auto skill=Used(u);if(!skill)return 0;if(clock->ticks>unsigned(skill->p1)){sub_000000014029D1C0(u,12,0);return 0;}auto missile=static_cast<D2UnitStrc*>(sub_00000001401BFEB0(u,id,level));if(!missile)return 0;sub_00000001400C9BA0(reinterpret_cast<sub_00000001401CD710_Unit*>(missile));SetVector(missile,0,0,sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->clientCalc,id,level));SetFlag(missile);if(u)u->flags&=~0x40u;return 1;}



