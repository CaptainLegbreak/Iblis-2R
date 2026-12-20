#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Seed{unsigned low,high;};struct Path{unsigned short z,x,z4,y;char a[8];int staticX,staticY;};
struct D2UnitStrc{int type;char a4[0x24];Seed seed;char a30[8];Path*path;char a40[0x17D];unsigned char version;};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"verified actual descriptor");
struct Record_1400DD730;
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
struct MissileRow{char a[0xC0];unsigned char velocity;};
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
int sub_00000001401C3130(D2UnitStrc*,D2UnitStrc*,int,int); // 0x1401C3130
// Complete public Unknown_004DF4B0.cpp705 UpdateInfernoAnimation supplies ordinary role and all four args; remains opaque.
__forceinline unsigned Random(Seed*seed){const unsigned long long next=static_cast<unsigned long long>(seed->high)+static_cast<unsigned long long>(seed->low)*0x6AC690C5u;seed->high=static_cast<unsigned>(next>>32);seed->low=static_cast<unsigned>(next);return static_cast<unsigned>(next);}
__forceinline unsigned Limited(Seed*seed,int max){if(max<=0)return 0;if((max-1)&max)return Random(seed)%max;return Random(seed)&(max-1);}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
// Full primary Unknown_004DF4B0.cpp748 CltCreateSkillMissile. Modern nine-input order independently confirmed by whole parents54/56 and own target. Random-velocity bool and Create ordinal are actual local new inputs, fully retained.
// 0x1401C3300
D2UnitStrc*sub_00000001401C3300(D2UnitStrc*u,int missile,const int*velocityTable,int tx,int ty,int id,int level,bool randomVelocity,int ordinal){D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=0x25;p.owner=u;D2_ASSERT(u);if(Limited(&u->seed,4)>0)p.flags=0x4025;p.missile=missile;p.x=X(u);p.y=Y(u);p.targetX=tx;p.targetY=ty;p.skill=id;p.level=level;auto row=reinterpret_cast<MissileRow*>(sub_00000001400DD730(u->version,missile));if(!row)return nullptr;if(randomVelocity)p.velocity=row->velocity+velocityTable[Limited(&u->seed,5)];else p.velocity=row->velocity;auto result=reinterpret_cast<D2UnitStrc*>(sub_00000001401316E0(&p,ordinal));if(!result)return nullptr;sub_00000001401C3130(u,result,id,level);return result;}
