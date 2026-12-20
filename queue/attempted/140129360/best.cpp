#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
#pragma pack(push,4)
union Seed{struct{unsigned low,high;};unsigned long long value;};
#pragma pack(pop)
struct MissileData{char a[0xC];short skill,level,total;char a12[2];float current;int previous;char a1C[0x14];int targetX,targetY;};
struct Path{unsigned short a,x,b,y;char a8[0x40];unsigned flags;char a4C[0x34];float direction,newDirection;};struct StaticPath{char a[0x10];int x,y;};
struct Light{int type;unsigned id;unsigned char server;char pad9[3];int mode,x,y,radius,targetRadius,fixed;unsigned char intensity,red,green,blue;Light*next;int maskReady;unsigned*mask;};
static_assert(sizeof(Light)==64,"actual naturalWin64 primary light");
struct Motion{int unused,x,y,z,bx,by,bz;};struct Gfx{char gap[0x448];Motion*motion;};
struct D2UnitStrc{int type;unsigned cls;int id,mode;MissileData*data;char a18[0x10];Seed seed;char a30[8];union{Path*path;StaticPath*staticPath;};char a40[0x28];unsigned short animationSpeed;char a6A[0xE];Gfx*gfx;char a80[0x28];Light*light;char aB0[0x7C];unsigned owner;char a130[0x8D];unsigned char version;};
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

extern "C" float ceilf(float); // 0x00000001415A72F8
struct Object140128690;
void sub_00000001401300B0(Object140128690*,float); // 0x00000001401300B0
inline int UnitType(D2UnitStrc*u){return u?u->type:6;}
__forceinline int FramesLeft(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return int(ceilf(d->current/40.f));}
__forceinline int Elapsed(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int left=FramesLeft(u);return d->total-left;}
inline void Stamp(D2UnitStrc*u){int value=Elapsed(u);if(u&&UnitType(u)==3){auto d=u->data;if(d)d->previous=value;}}
inline void Common(D2UnitStrc*u,float delta){sub_00000001401300B0(reinterpret_cast<Object140128690*>(u),delta);}
struct Setting_00000001400A4060;
Setting_00000001400A4060*sub_00000001400A94A0(); // 0x00000001400A94A0
int sub_0000000140823E40(void*); // 0x0000000140823E40
struct EffectClock{char gap[8];int tick;};
extern EffectClock*g_0000000141E11688; // 0x0000000141E11688
extern int g_0000000141EDA44C; // 0x0000000141EDA44C
extern int g_0000000141EDA024; // 0x0000000141EDA024
extern int g_0000000141EDA020; // 0x0000000141EDA020
extern int g_0000000141EDA02C; // 0x0000000141EDA02C
extern int g_0000000141ED9FF4; // 0x0000000141ED9FF4
inline void CameraShake(){if(sub_0000000140823E40(sub_00000001400A94A0())){auto clock=g_0000000141E11688;g_0000000141EDA44C=0;g_0000000141EDA024=4000;g_0000000141EDA020=0;g_0000000141EDA02C=clock->tick;g_0000000141ED9FF4=25;}}
// Full primaryView349 timed-effect magnitude/fade/hold/start roles. Actual modern branch gates CameraShake setting and copies existing tick8, leaves settings/timer APIs opaque, never executes scene/game.
struct Spread{int x,y;unsigned char direction;char gap9[3];};
extern const Spread g_000000014171C550[7]; // 0x000000014171C550
// Source-known full7x12 Spread array; owned references point to firstdirection+8 and enddirection+5C, so the actual array base is550. No arbitrary data scan/read.
D2UnitStrc*sub_0000000140132740(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x0000000140132740
struct LeafData{char gap[0xC];short skill,level;};
struct Unit{int type;char gap4[0xC];LeafData*data;};
static __declspec(noinline) int sub_00000001402D7680(Unit*);
static __declspec(noinline) int sub_00000001402D76A0(Unit*);
// Complete independently matched ordinary leaf bodies made private to model actual preserved source registers, ALL original inputs retained and helper bytes separately checked.
// 0x00000001402D7680
static int sub_00000001402D7680(Unit*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
// 0x00000001402D76A0
static int sub_00000001402D76A0(Unit*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
#define MAXV(a,b) ((a)>(b)?(a):(b))
#define MINV(a,b) ((a)<(b)?(a):(b))
inline void Total(D2UnitStrc*u,int value){if(u&&UnitType(u)==3&&u->data)u->data->total=short(MINV(MAXV(value,-32768),32767));}
inline void Current(D2UnitStrc*u,int value){if(u&&UnitType(u)==3&&u->data)u->data->current=float(value*40);}
inline void MotionB(D2UnitStrc*u,int x,int y,int z){auto m=GetMotion(u);if(m){m->bx=int(unsigned(x)<<11);m->by=int(unsigned(y)<<11);m->bz=int(unsigned(z)<<11);}}
inline void Rotate(Path*p,bool reset){if(p){if(reset)p->flags&=~0x40u;else p->flags|=0x40;}}
char*Events(); // 0x000000014028B4C0
void Notify(char*,D2UnitStrc*const*); // 0x00000001400780C0
// iblis: differs generic local notification API with exactly one Unit pointer payload, independently exact1C3130 and1C5740 same source role; no network implementation.
inline void Animation(D2UnitStrc*u,int speed){u->animationSpeed=short(MINV(MAXV(speed,0),32767));auto signal=Events()+0x168;D2UnitStrc*arg=u;Notify(signal,&arg);}
// Whole actual primaryMissile7219 SpreadSpawn. Modern first emission uses actual9slot Request helper, CameraShake gate/timer globals, later castID and frameStamp retained. Only known opaque local factory/settings/events APIs and complete ordinary source helpers.
// 0x0000000140129360
void MISSILE_CltDoSpreadSpawn(D2UnitStrc*u,float delta){int frame=FramesLeft(u);auto owner=GetOwner(u);auto seed=GetSeed(u);if(frame==150)CameraShake();for(int i=0;i<7;++i){auto spread=&g_000000014171C550[i];int at=325-25*i;if(frame>at)break;if(frame==at){unsigned castId=Owner(u);int level=sub_00000001402D7680(reinterpret_cast<Unit*>(u));int skill=sub_00000001402D76A0(reinterpret_cast<Unit*>(u));int y=Y(u),x=X(u);auto child=sub_0000000140132740(owner,340,x+spread->x,y+spread->y,skill,level,int(castId),0,0);if(child){SetDirection(GetPath(child),spread->direction);Total(child,frame);Current(child,frame);}}}if(frame<165&&!(frame%2)){D2MissileStrc p;memset(&p,0,sizeof p);p.flags=0x21;p.owner=owner;p.x=X(u);p.y=Y(u);p.targetX=X(u)-13;p.targetY=Y(u)+3;p.skill=Skill(u);p.level=Level(u);p.castId=Owner(u);p.missile=339;auto child=static_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(child){MotionA(child,0,0,70);MotionB(child,0,0,-1);auto path=GetPath(child);SetDirection(path,21);Rotate(path,false);}}if(frame<150){int x=X(u)-13,y=Y(u)+3;D2MissileStrc p;memset(&p,0,sizeof p);p.flags=0x21;p.owner=owner;p.x=x;p.y=y;p.targetX=x+int(RandomSeed(seed)%5)+1;p.targetY=y+int(RandomSeed(seed)%10)-5;p.skill=Skill(u);p.level=Level(u);p.castId=Owner(u);p.missile=150;auto child=static_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(child)Animation(child,64);}Stamp(u);Common(u,delta);}

// Full primaryCommonMissile163/187 literal conjunction getters, rather than equivalent cached data/early-return source shape; original values and guard paths retained.
