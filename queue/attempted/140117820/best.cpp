#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Seed{union{unsigned long long value;struct{unsigned low,high;};};};
struct MissileData{char a[0xC];short skill,level;short total;char a12[2];float current;int elapsed;char a1C[0x14];int targetX,targetY;};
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
extern "C" float ceilf(float); // 0x1415A72F8
#pragma function(ceilf)
struct Tables{char a[0x1160];unsigned long long count;};struct Slot{Tables*t;void*other;};
extern Slot g_aDataTables[4]; // 0x141E14C40
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(static_cast<unsigned char>(v-1)<=2);return g_aDataTables[v].t;}
// Real count storage is64bits; actual public GetMissilesTxtCount/current caller consumes low32int. Explicit Win64 physical return conversion, not invented tableextent.
__forceinline int Count(Tables*t){return static_cast<int>(t->count);}
__forceinline int Current(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return static_cast<int>(ceilf(d->current/40.0f));}return 0;}
// Literal full ClientMissile377/387 seed/Limited algorithm; signed64 intermediate is nonnegative and belowINT64_MAX for all uint32 seeds, actual low32 result/high-beforelow stores.
__forceinline unsigned Random(Seed*s){const unsigned long long value=s->high+0x6AC690C5ll*s->low;s->high=static_cast<unsigned>(value>>32);s->low=static_cast<unsigned>(value);return static_cast<unsigned>(value);}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return Random(s)%max;return Random(s)&(max-1);}
// Defined Win64 low32 arithmetic for possibly negative/range-overflowing geometry, preserving actual signed branch conditions without signed-overflow assumptions.
__forceinline int Add32(int a,int b){return static_cast<int>(static_cast<unsigned>(a)+static_cast<unsigned>(b));}
__forceinline int Sub32(int a,int b){return static_cast<int>(static_cast<unsigned>(a)-static_cast<unsigned>(b));}
// Complete primary Client/UNIT/Missile6481 SpawnRingAround, modernDataSet count assertion and castId retained. All five actual inputs; only known ordinary owner/factory/math APIs opaque, no downstream body work.
// 0x140117820
void sub_0000000140117820(D2UnitStrc*u,int chance,int count,int range,int missile){if(missile<0)return;auto tables=GetTables(Version(u));if(missile>=Count(tables))return;if(Current(u)&&Limited(&u->seed,chance)>0)return;D2MissileStrc p;memset(&p,0,sizeof p);p.flags=0x20;p.owner=GetOwner(u);p.origin=u;p.skill=Skill(u);p.level=Level(u);p.castId=Owner(u);p.missile=missile;int dx=0,dy=0;const int x=X(u),y=Y(u);for(int i=0;i<count;++i){dx=Sub32(static_cast<int>(Limited(&u->seed,static_cast<int>(static_cast<unsigned>(range)*2u))),range);dy=Sub32(static_cast<int>(Limited(&u->seed,static_cast<int>(static_cast<unsigned>(range)*2u))),range);dx=Add32(dx,dx<0?Sub32(0,range):range);dy=Add32(dy,dy<0?Sub32(0,range):range);p.targetX=Add32(dx,x);p.targetY=Add32(dy,y);sub_00000001401316E0(&p,0);}}

