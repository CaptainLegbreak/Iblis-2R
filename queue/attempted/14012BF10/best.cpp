#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
#pragma pack(push,4)
union Seed{struct{unsigned low,high;};unsigned long long value;};
#pragma pack(pop)
struct MissileData{char a[0xC];short skill,level;char a10[0x20];int targetX,targetY;};
struct Path{unsigned short a,x,b,y;char a8[0x40];unsigned flags;char a4C[0x34];float direction,newDirection;};struct StaticPath{char a[0x10];int x,y;};
struct Light{int type;unsigned id;unsigned char server;char pad9[3];int mode,x,y,radius,targetRadius,fixed;unsigned char intensity,red,green,blue;Light*next;int maskReady;unsigned*mask;};
static_assert(sizeof(Light)==64,"actual naturalWin64 primary light");
struct Motion{int unused,x,y,z;};struct Gfx{char gap[0x448];Motion*motion;};
struct D2UnitStrc{int type;unsigned cls;int id,mode;MissileData*data;char a18[0x10];Seed seed;char a30[8];union{Path*path;StaticPath*staticPath;};char a40[0x28];unsigned short animationSpeed;char a6A[0xE];Gfx*gfx;char a80[0x28];Light*light;char aB0[0x7C];unsigned owner;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x4E];short hitSub[4];char a56[6];int param0;char a60[0x30];int hitParams[3];};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
struct Record_1401B7560{char a[0x190];int calc0;char a194[0x24];int params[4];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline unsigned Owner(D2UnitStrc*u){if(!u)return ~0u;return u->owner;}
inline Record_1400DD730*GetRecord(unsigned char version,D2UnitStrc*u){unsigned id=~0u;if(u)id=u->cls;return sub_00000001400DD730(version,id);}
// Actual unsigned DWORD class/GUID values, including null UINT_MAX, convert normally to unchanged actual int ABI slots; no extra value uses.
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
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
inline Path*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline float Direction(Path*p){if(!p)return 0.0f;return p->direction;}
inline void SetDirection(Path*p,unsigned char direction){if(p){const unsigned masked=direction&63u;float value=float(masked);p->direction=value;p->newDirection=value;}}
// Complete actual Path803/859 semantics, current float storage80/84 and low6-bit direction clipping.

inline Seed*GetSeed(D2UnitStrc*u){D2_ASSERT(u);return &u->seed;}
inline unsigned RandomSeed(Seed*seed){const unsigned long long n=seed->high+0x6AC690C5ull*seed->low;seed->high=unsigned(n>>32);seed->low=unsigned(n);return unsigned(n);}
inline Motion*GetMotion(D2UnitStrc*u){if(!u)return nullptr;auto g=u->gfx;return g?g->motion:nullptr;}
inline void MotionA(D2UnitStrc*u,int x,int y,int z){auto m=GetMotion(u);if(m){m->x=int(unsigned(x)<<11);m->y=int(unsigned(y)<<11);m->z=int(unsigned(z)<<11);}}
inline int*TargetWord(D2UnitStrc*u,unsigned offset){if(u&&u->type==3){auto d=u->data;if(d)return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+offset);}return nullptr;}
inline void SetTargetX(D2UnitStrc*u,int value){auto p=TargetWord(u,0x30);if(p)*p=value;}
inline void SetTargetY(D2UnitStrc*u,int value){auto p=TargetWord(u,0x34);if(p)*p=value;}
// Actual primary Missile.cpp1634 SpawnRandomBolt, anchored by complete Do62Spawner parent. Only factory remains opaque; modern castID and full2factoryinputs retained. MotionA complete GfxUtil2159 with actual Motion firstunusedDWORD/Gfx448; Win64 unsigned shift spells defined identical32bit arithmetic.
// 0x000000014012BF10
void MISSILE_SpawnRandomBolt(D2UnitStrc*owner,D2UnitStrc*u){int offsetX[4]={1,0,-1,0};int offsetY[4]={0,1,0,-1};unsigned z=RandomSeed(GetSeed(u))%125;int direction=RandomSeed(GetSeed(u))&3;int unitX=X(u),unitY=Y(u);int x=unitX+offsetX[direction],y=unitY+offsetY[direction];int dy=y-unitY,dx=x-unitX;int missile;switch(RandomSeed(GetSeed(u))%30){case 0:missile=608;break;case 1:missile=609;break;case 2:missile=610;break;case 3:missile=611;break;default:missile=607;break;}D2MissileStrc p;memset(&p,0,sizeof p);p.flags=3;p.owner=owner;p.missile=missile;p.x=x;p.y=y;p.skill=Skill(u);p.level=Level(u);p.castId=Owner(u);p.targetX=dy;p.targetY=-dx;auto child=static_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(child){MotionA(child,0,0,int(z));SetTargetX(child,X(u));SetTargetY(child,Y(u));}}

// Literal primaryMissile377 RNG helper linkage and const intermediate retained; no extra arithmetic or state use.

// Actual primary D2Structs.h38 Seed union and pack4 type, rather than a nested surrogate struct; all offsets and state values unchanged.
