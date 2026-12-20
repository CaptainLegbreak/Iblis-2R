
## 2r-lanes0406-esk (esk), 2026-12-19 20:03:38

Faithful complete FallingSpawn source: current candidate is 1161 raw / 1147 normalized versus native1175. Five bounded scratch launches. Both actual retail assertions are preserved. Earlier1088 normalized snapshots omitted the actual Unit assertion and are rejected for fidelity; do not adopt metric-favored earlier sources.

Actual specialization127C60 is independently source-proved one-variable Unit entry embedding generic constants(10,380,u), and peer freshly logged its full562B EQUAL. No omitted used input or helper-clobber assumption. Current version is evaluated before FramesLeft, preserving both assertions. Full actual nullable Type/Skill/Level and Elapsed-before-Stamp hierarchy, complete generic Ballistic(speed,frames), full152B descriptor, canonical six-input formula and opaque factory/common APIs retained.

Latest probe reordered captured row field pointers(after,calc,before) and captured X before the pure limited RNG; normalized length remained1147. Source lifetime/evaluation probe did not solve remaining motion/RNG/register publication phases. No flags, barriers, extra uses or false purity assumptions introduced. Current complete source is the portable fidelity baseline, not an EQUAL claim.
#include "D2Assert.h"
extern "C" float ceilf(float); // 0x1415A72F8
#pragma function(ceilf)
extern "C" void*memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Seed{unsigned low,high;};struct Data{char gap[0xC];short skill,level,total;char a12[2];float current;int elapsed;};
struct Path{unsigned short fracX,x,fracY,y;char a8[8];int staticX,staticY;};
struct Vec3{int x,y,z;};struct Motion{unsigned flags;Vec3 pos,velocity;int ax,ay,accel;char a28[0x20];float time;};struct Gfx{char a[0x448];Motion*motion;};
struct D2UnitStrc{int type,classId,id,mode;Data*data;char a18[0x10];Seed seed;char a30[8];Path*path;char a40[0x38];Gfx*gfx;char a80[0xAC];int extra;char a130[0x8D];unsigned char version;};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;int input9=0;char payload7C[0x10];bool unknown8C=false;int unknown90=0;};
static_assert(sizeof(D2MissileStrc)==152,"real descriptor");
struct Row{char a[0x5C];int param0,param1;char a64[0x58];int rangeCalc;char tail[0x10C];};static_assert(sizeof(Row)==0x1CC,"actual missile row");
struct Tables{char a[0x1158];Row*rows;unsigned long long count;};struct Slot{Tables*table;void*unused;};
extern Slot g_0000000141E14C40[4]; // 0x141E14C40
inline Row*Record(unsigned char v){D2_ASSERT(v>=1&&v<=3);auto t=g_0000000141E14C40[v].table;if(379ull<t->count)return t->rows+379;return nullptr;}
struct Unit;struct Unit_14006EC60;Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
inline D2UnitStrc*Owner(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));}
void MISSILE_SpawnIzualMist(D2UnitStrc*); // 0x140127C60
// Actual one-variable specialization independently proved by peer's complete owned562B body: fullgenericSpawnScattered(10,380,u), both constants embedded. This is NOT the classic3-input entry or an omitted used argument.
int MISSILE_EvaluateMissileFormula(unsigned char,D2UnitStrc*,D2UnitStrc*,unsigned,int,int); // 0x1402C1B20
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct Object140128690;void sub_00000001401300B0(Object140128690*,float); // 0x1401300B0
inline unsigned char Version(D2UnitStrc*u){if(u)return u->version;return 0;}
inline int Type(D2UnitStrc*u){if(!u)return 6;return u->type;}
inline int Current(D2UnitStrc*u){if(u&&Type(u)==3){auto d=u->data;if(!d)return 0;return(int)ceilf(d->current/40.f);}return 0;}
inline int Skill(D2UnitStrc*u){if(u&&Type(u)==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&Type(u)==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline int Extra(D2UnitStrc*u){return u?u->extra:-1;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
__forceinline unsigned Random(Seed*s){unsigned long long n=s->high+0x6AC690C5ll*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return(unsigned)n;}
__forceinline unsigned Limited(Seed*s,int n){if(n<=0)return 0;if((n-1)&n)return Random(s)%(unsigned)n;return Random(s)&(unsigned)(n-1);}
inline int Add(int a,int b){return(int)((unsigned)a+(unsigned)b);}inline int Sub(int a,int b){return(int)((unsigned)a-(unsigned)b);}
inline Motion*GetMotion(D2UnitStrc*u){auto g=u->gfx;if(g)return g->motion;return nullptr;}
inline void SetD(D2UnitStrc*u,int z){auto m=GetMotion(u);if(m){m->ax=0;m->ay=0;m->accel=(int)((long long)z*2048);}}
inline const int& Max(const int&a,const int&b){return a<b?b:a;}
inline void Ballistic(D2UnitStrc*u,int speed,int inputFrames){auto m=GetMotion(u);if(!m)return;m->flags|=2;int a=m->accel;const int frames=Max(inputFrames,1);int fixed=(int)((long long)speed*2048);m->time=(float)(int)((unsigned)frames*40u);m->pos.x=0;m->pos.y=0;m->pos.z=fixed;if(!a){a=-4096;m->accel=a;}m->velocity.x=0;m->velocity.y=0;int product=(int)((unsigned)frames*(unsigned)frames*(unsigned)a);int top=(int)(0u-(unsigned)fixed-(unsigned)(product/2));m->velocity.z=top/frames;}
inline void ClearFlag(D2UnitStrc*u){auto m=GetMotion(u);if(m)m->flags&=~2u;}
inline int Elapsed(D2UnitStrc*u){if(u&&Type(u)==3){auto d=u->data;if(!d)return 0;int n=Current(u);return d->total-n;}return 0;}
inline void Stamp(D2UnitStrc*u){int n=Elapsed(u);if(u&&Type(u)==3){auto d=u->data;if(d)d->elapsed=n;}}
// Full primaryMissile7705 FallingSpawn, current dynamicRange uses existing matched6-input MissileFormula with actualrowBC. Record+field integer-address views preserve observed null-row fallback address formation without a new unchecked null-derived pointer expression; no record validity assumption/assertion added. Literal original parameter constants379/380/382 and all known APIs retained. Motion math uses defined low32 product and safe signed64 fixedpoint scaling.
// 0x140128EC0
void sub_0000000140128EC0(D2UnitStrc*u,float delta){unsigned char version=Version(u);int frame=Current(u);auto row=Record(version);auto base=reinterpret_cast<unsigned long long>(row);auto after=reinterpret_cast<const int*>(base+0x60);auto rangeCalc=reinterpret_cast<const int*>(base+0xBC);auto before=reinterpret_cast<const int*>(base+0x5C);auto owner=Owner(u);MISSILE_SpawnIzualMist(u);int range=MISSILE_EvaluateMissileFormula(version,u,owner,(unsigned)*rangeCalc,379,Level(u));if(frame<Sub(range,*before)&&frame>Sub(range,*after)&&owner){D2_ASSERT(u);auto seed=&u->seed;int originX=X(owner);int tx=Sub(Add(originX,(int)Limited(seed,10)),5);D2MissileStrc p;memset(&p,0,sizeof p);p.targetX=tx;p.flags=0x20;p.owner=owner;p.origin=u;p.targetY=Add(Sub((int)Limited(seed,10),5),Y(owner));p.skill=Skill(u);p.level=Level(u);p.castId=Extra(u);p.missile=382;auto child=reinterpret_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(child){int z=-(int(Limited(seed,3))+3);SetD(child,z);Ballistic(child,0,15);ClearFlag(child);}}Stamp(u);sub_00000001401300B0(reinterpret_cast<Object140128690*>(u),delta);}
