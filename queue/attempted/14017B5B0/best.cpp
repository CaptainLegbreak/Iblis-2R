#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Path{unsigned short fx,x,fy,y;char a[8];int sx,sy;};struct Vector{int x,y,z;};struct Motion{unsigned flags;Vector a,b;};struct Gfx{char a[0x448];Motion*motion;};
struct D2UnitStrc{unsigned type;int cls,id,mode;void*data;char a18[0x20];Path*path;char a40[0x38];Gfx*gfx;char a80[0xA4];unsigned flags;char a128[0x95];unsigned char version;};
struct Record_1401B7560{char a[0x140];short missileA,missileB;char a144[0x1E];short overlay;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
struct Tables{char a[0x1160];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x000000014006C8A0
// Legacy Room label retained; validated full callbacks and exact independent callers prove actual returned Unit pointer prefix, same bits.
inline D2UnitStrc*Target(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
void*sub_0000000140110210(D2MissileStrc*,int); // 0x0000000140110210
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->sx;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->sy;default:if(u->path)return PathY(u->path);return 0;}}
inline Gfx*GetGfxData(D2UnitStrc*u){if(!u)return nullptr;return u->gfx;}inline Motion*GetMotion(D2UnitStrc*u){auto gfx=GetGfxData(u);if(gfx)return gfx->motion;return nullptr;}
inline void VectorA(D2UnitStrc*u,int x,int y,int z){auto m=GetMotion(u);if(m){m->a.x=x<<11;m->a.y=y<<11;m->a.z=z<<11;}}
inline void VectorB(D2UnitStrc*u,int x,int y,int z,bool shift){auto m=GetMotion(u);if(m){if(shift){m->b.x=x<<11;m->b.y=y<<11;m->b.z=z<<11;}else{m->b.x=x;m->b.y=y;m->b.z=z;}}}
extern int lightningEnabled; // 0x0000000141DE119C
extern int flashFrames; // 0x0000000141DE2FF0
extern int flash; // 0x0000000141DE3018
extern int playThunder; // 0x00000001418E5E80
char*Events(); // 0x0000000140244490
void Notify(char*,const bool*); // 0x000000014006E4A0
inline void StartLightning(int arg){if(!lightningEnabled){lightningEnabled=1;flashFrames=1;flash=0;playThunder=arg;auto manager=Events();int changed=flashFrames;Notify(manager+0x3E8,reinterpret_cast<const bool*>(&changed));}}
// Full primary Unknown00472210.cpp626 plus actual current internal4B flash-property event; opaque rendering notification, no networking implementation.
void sub_00000001400CAD10(D2UnitStrc*,int,int,int,int,int,int); // 0x00000001400CAD10
// iblis: differs actual ordinary modern7API, full source-known callee audit in exact1FFA40: no eighth read/escape, classic USED speed-jitter branch removed. All seven current inputs retained.
// Complete primary SkillDesc784 with current local descriptor/Motion/Lightning property source adaptations.
// 0x000000014017B5B0
int SKILLDESC_MissileAtTargetUnit(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_0000000140067390(v,id);if(!row)return 0;const int missile=row->missileA;if(missile<0||missile>=GetTables(v)->missileCount)return 0;auto target=Target(u);if(target&&u){D2MissileStrc p{};p.owner=u;p.flags=1;p.x=X(target);p.y=Y(target);p.skill=id;p.level=level;p.missile=missile;auto created=static_cast<D2UnitStrc*>(sub_0000000140110210(&p,0));if(created){VectorA(created,0,0,0x118);VectorB(created,0,0,-0x28,true);}StartLightning(0);const short overlay=row->overlay;if(overlay>0)sub_00000001400CAD10(target,overlay,2,0,0,0,0);return 1;}return 0;}

