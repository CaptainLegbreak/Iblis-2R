#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Path{unsigned short fx,x,fy,y;char a[8];int sx,sy;};struct Vector{int x,y,z;};struct Motion{unsigned flags;Vector a,b;};struct Gfx{char a[0x448];Motion*motion;};
struct D2UnitStrc{unsigned type;int cls,id,mode;void*data;char a18[0x20];Path*path;char a40[0x38];Gfx*gfx;char a80[0xA4];unsigned flags;char a128[0x95];unsigned char version;};
struct Record_1401B7560{char a[0x140];short missileA,missileB;char a144[0x1E];short overlay;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
struct Tables{char a[0x1128];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x000000014006C8A0
// Legacy Room label retained; validated full callbacks and exact independent callers prove actual returned Unit pointer prefix, same bits.
inline D2UnitStrc*Target(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
void*sub_0000000140110210(D2MissileStrc*,int); // 0x0000000140110210
void sub_00000001400B96B0(D2UnitStrc*,int,int); // 0x00000001400B96B0
// Full ordinary primary Monster.cpp1633 SpawnBloodMissiles role, opaque unchanged. No RNG/body reconstruction here.
// Complete primary SkillsMon1249, actual local152B descriptor.
// 0x00000001401BADB0
int SKILLSMON_MissileFromTarget(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_0000000140067390(v,id);if(!row)return 0;if(row->missileB<0||row->missileB>=GetTables(v)->missileCount)return 0;auto target=Target(u);if(!target)return 0;sub_00000001400B96B0(target,3,0);D2MissileStrc p;memset(&p,0,sizeof(p));p.missile=row->missileB;p.skill=id;p.level=level;p.owner=target;p.origin=target;sub_0000000140110210(&p,0);return 1;}
