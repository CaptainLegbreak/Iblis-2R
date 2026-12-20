#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Seed{union{unsigned long long value;struct{unsigned low,high;};};};
struct MissileData{char a[0xC];short skill,level;char a10[0x20];int targetX,targetY;};
struct Path{unsigned short a,x,b,y;char a8[0x40];unsigned flags;char a4C[0x34];float direction,newDirection;};struct StaticPath{char a[0x10];int x,y;};
struct Light{int type;unsigned id;unsigned char server;char pad9[3];int mode,x,y,radius,targetRadius,fixed;unsigned char intensity,red,green,blue;Light*next;int maskReady;unsigned*mask;};
static_assert(sizeof(Light)==64,"actual naturalWin64 primary light");
struct D2UnitStrc{int type;unsigned cls;int id,mode;MissileData*data;char a18[0x10];Seed seed;char a30[8];union{Path*path;StaticPath*staticPath;};char a40[0x28];unsigned short animationSpeed;char a6A[0x3E];Light*light;char aB0[0x7C];unsigned owner;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x4E];short hitSub[4];char a56[6];int param0;char a60[0x30];int hitParams[3];};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
struct Record_1401B7560{char a[0x190];int calc0;char a194[0x24];int params[4];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline unsigned Owner(D2UnitStrc*u){if(!u)return ~0u;return u->owner;}
inline Record_1400DD730*GetRecord(unsigned char version,D2UnitStrc*u){unsigned id=~0u;if(u)id=u->cls;return sub_00000001400DD730(version,id);}
// Actual unsigned DWORD class/GUID values, including null UINT_MAX, convert normally to unchanged actual int ABI slots; no extra value uses.
inline int Skill(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return PathY(u->path);return 0;}}
struct Unit;struct Unit_14006EC60;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x000000014006EC60
inline D2UnitStrc*GetOwner(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));}
// Known ordinary owner API remains opaque; same actual Unit projection, no downstream body work.
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x14];int range;char payload60[8];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual descriptor extent");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x00000001401316E0
// Known opaque local factory, both actual inputs retained.
// Non-original defined Win64 pointer-value projection of observed optional target members; both actual data-null and adjusted-address-null guards preserved, no C++ null-pointer arithmetic.
inline int*TargetPointer(D2UnitStrc*u,unsigned offset){if(u&&u->type==3){auto data=u->data;if(data)return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+offset);}return nullptr;}
inline int TargetX(D2UnitStrc*u){auto p=TargetPointer(u,0x30);return p?*p:0;}
inline int TargetY(D2UnitStrc*u){auto p=TargetPointer(u,0x34);return p?*p:0;}
inline unsigned long long Roll64(Seed*s){unsigned long long value=s->high+0x6AC690C5ull*s->low;s->value=value;return value;}
inline unsigned long long NextHL(Seed*s,unsigned long long previous){unsigned long long value=(previous>>32)+0x6AC690C5ull*unsigned(previous);s->high=unsigned(value>>32);s->low=unsigned(value);return value;}
// Literal primary Missile.cpp413/420 two actual RNG functions, not cryptographic protection.
// Complete primary Missile.cpp4157 ScatterNoUnit; modern known capped-charged initializer selector1/targetX initArg moved into actual152B request instead of old post-create direct call.
// 0x0000000140129A10
int MISSILE_CltHitScatterNoUnit(D2UnitStrc*u,D2UnitStrc*target){if(target)return 0;D2_ASSERT(u);auto seed=&u->seed;seed->low=unsigned(TargetY(u));seed->high=666;int count=TargetX(u);int x=X(u),y=Y(u);D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=0x21;p.owner=GetOwner(u);p.x=x;p.y=y;p.missile=349;p.skill=Skill(u);p.level=Level(u);p.castId=Owner(u);for(int i=0;i<count;++i){auto value=Roll64(seed);int targetX=int(unsigned(value)%20)-10+x;value=NextHL(seed,value);int targetY=int(unsigned(value)%20)-10+y;p.targetX=targetX;p.targetY=targetY;if(targetX==x&&targetY==y){--i;continue;}p.initializer=1;p.initArg=targetX;sub_00000001401316E0(&p,0);}return 1;}
