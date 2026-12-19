#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Path{unsigned short zero,x,zero4,y;char a[8];int staticX,staticY;};
struct MissileData{char prefix[0x30];int targetX,targetY;};
struct Unit{unsigned type;char a4[0xC];MissileData*data;char a18[0x20];Path*path;char a40[0xE4];unsigned flags;char a128[0x95];unsigned char version;};
struct D2MissileStrc{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"verified request extent");
struct Record_1401B7560;Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
int sub_0000000140200DF0(Unit*,int); // 0x140200DF0
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct Tables{char prefix[0x1160];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs established actual16B dataset slot and missiles-count projection.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
inline void SetX(Unit*u,int x){if(u&&u->type==3&&u->data)u->data->targetX=x;}
inline void SetY(Unit*u,int y){if(u&&u->type==3&&u->data)u->data->targetY=y;}
// Complete primary SkillDesc.cpp5711 TurnedMissile; all direct APIs source-known and opaque; literal common Missile.cpp target setters.
// 0x1401F8E20
int sub_00000001401F8E20(Unit*u,int id,int level){const auto version=Version(u);if(!sub_000000014006CD90(version,id))return 0;const int missile=sub_0000000140200DF0(u,id);if(missile<0||missile>=GetTables(version)->missiles)return 0;int x,y;if(!sub_00000001401B7730(u,&x,&y))return 0;if(u)u->flags|=0x40;D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=2;p.missile=missile;p.owner=u;p.origin=u;p.skill=id;p.level=level;p.targetX=x-X(u);p.targetY=y-Y(u);auto result=reinterpret_cast<Unit*>(sub_00000001401316E0(&p,0));if(!result)return 0;SetX(result,-p.targetY);SetY(result,p.targetX);return 1;}
