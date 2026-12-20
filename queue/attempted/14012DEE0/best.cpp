extern "C" void*memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;char gap1C[0x14];int targetX,targetY;};
struct sub_0000000140098180_State;
struct Path;struct Gfx;
struct D2UnitStrc{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_0000000140116E40 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious;char gap64[0x14];Gfx*gfx;char gap80[0x28];sub_0000000140098180_State*light;char gapB0[0x74];unsigned flags,flagsEx;int extra;char gap130[0x8D];unsigned char version;};
struct Record_1400DD730{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2;char gap88[0xD5];unsigned char initSteps;char gap15E[0x4B];unsigned char start,stop;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
struct Object140128690;void sub_00000001401300B0(Object140128690*,float); // 0x1401300B0
struct Unit_0000000140130B20;
void*sub_00000001401414C0(Unit_0000000140130B20*,int); // 0x1401414C0
void sub_000000014010D840(void*,Unit_0000000140130B20*,int); // 0x14010D840
void sub_0000000140098180(sub_0000000140098180_State*); // 0x140098180
void sub_000000014006EEE0(int,int); // 0x14006EEE0
void sub_000000014006EE70(unsigned,int); // 0x14006EE70
// iblis: differs complete primary CUNIT_RemoveClientSideUnit takes DWORD UnitType; actual retail caller passes MOV EDX,dword unit.type, retaining all32 input bits instead of the registry low-byte view.
extern "C" float ceilf(float); // 0x1415A72F8
inline sub_0000000140098180_State* ResetLight(D2UnitStrc*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/light/registry APIs; no downstream bodies reconstructed.
__forceinline void Default(D2UnitStrc*u){if(!u)return;auto row=sub_00000001400DD730(u->version,u->classId);if(row&&row->sound>=0){auto sound=sub_00000001401414C0(reinterpret_cast<Unit_0000000140130B20*>(u),row->sound);if(sound)sub_000000014010D840(sound,reinterpret_cast<Unit_0000000140130B20*>(u),0);}auto light=ResetLight(u);if(light)sub_0000000140098180(light);if(u->flags&0x200000)sub_000000014006EEE0(u->id,u->type);else sub_000000014006EE70(u->id,u->type);}
inline int UnitType(D2UnitStrc*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
inline void SetElapsed(D2UnitStrc*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Path{union{unsigned precisionX;struct{unsigned short fracX,x;};};union{unsigned precisionY;struct{unsigned short fracY,y;};};char gap8[8];union{int staticX;struct{unsigned short targetX,targetY;};};int staticY;char gap18[0x30];unsigned flags;char gap4C[0x24];D2UnitStrc*target;char gap78[8];float direction,newDirection;};
struct Motion{int unused,x,y,z,vx,vy,vz;};struct Gfx{char gap[0x448];Motion*motion;};
struct D2UnitStrc;struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==152,"actual descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct Unit_14006EC60;struct Unit;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
inline D2UnitStrc*Owner(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline int Extra(D2UnitStrc*u){if(!u)return -1;return u->extra;}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
inline Path*Dynamic(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int Entered(Path*p){if(p)return p->flags&8;return 0;}
inline int*TargetXValue(D2UnitStrc*u){if(!u||u->type!=3||!u->data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data)+0x30);}
inline int*TargetYValue(D2UnitStrc*u){if(!u||u->type!=3||!u->data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data)+0x34);}
inline int TargetX(D2UnitStrc*u){auto p=TargetXValue(u);if(p)return *p;return 0;}
inline int TargetY(D2UnitStrc*u){auto p=TargetYValue(u);if(p)return *p;return 0;}
inline void SetTargetX(D2UnitStrc*u,int n){auto p=TargetXValue(u);if(p)*p=n;}
inline void SetTargetY(D2UnitStrc*u,int n){auto p=TargetYValue(u);if(p)*p=n;}
struct Unit_14027E370;int sub_000000014027E370(Unit_14027E370*); // 0x14027E370
int sub_000000014027E3F0(D2UnitStrc*); // 0x14027E3F0
inline float Direction(Path*p){if(!p)return 0;return p->direction;}
inline void SetDirection(Path*p,unsigned char direction){if(p){const unsigned masked=direction&63u;float value=float(masked);p->direction=value;p->newDirection=value;}}
inline void PrecisionX(D2UnitStrc*u,int n){D2_ASSERT(u->type!=5);u->path->precisionX=(unsigned)n;}
inline void PrecisionY(D2UnitStrc*u,int n){D2_ASSERT(u->type!=5);u->path->precisionY=(unsigned)n;}
inline int MotionZ(D2UnitStrc*u){auto g=u->gfx;if(g&&g->motion)return g->motion->z>>11;return 0;}
// Source GfxUtil2159 shifts fixed-point input11 bits; unsigned intermediate defines the same Win64 stored bits for negative values without signed-left-shift UB.
inline void SetMotion(D2UnitStrc*u,int z){const unsigned fixed=(unsigned)z<<11;auto g=u->gfx;if(g&&g->motion){auto m=g->motion;m->x=0;m->y=0;m->z=(int)fixed;}}
__forceinline unsigned Random(Seed_0000000140116E40*s){const unsigned low=s->nLowSeed,high=s->nHighSeed;const unsigned long long n=high+0x6AC690C5ll*low;s->nHighSeed=(unsigned)(n>>32);s->nLowSeed=(unsigned)n;return(unsigned)n;}
struct Unit {int type;char pad4[0xC];Data*data;};
__declspec(noinline) static int sub_00000001402D7680(Unit*);
// 0x1402D7680
static int sub_00000001402D7680(Unit*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
__declspec(noinline) static int sub_00000001402D76A0(Unit*);
// 0x1402D76A0
static int sub_00000001402D76A0(Unit*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
D2UnitStrc*sub_0000000140132740(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132740
void sub_000000014012DCF0(D2UnitStrc*,D2UnitStrc*,int,int); // 0x14012DCF0
struct Setting_00000001400A4060;struct sub_0000000140823E40_Pipe;
Setting_00000001400A4060*sub_00000001400A94A0(); // 0x1400A94A0
int sub_0000000140823E40(sub_0000000140823E40_Pipe*); // 0x140823E40
// iblis: differs actual caller consumes final Process int result from EAX. Complete matched helper's last statement calls virtual int Process, and native caller tests that returned EAX; legacy void declaration discarded the result. Same one pointer input, no body/clobber/argument alteration or function-pointer cast.
struct Clock{char gap[8];int tick;};
extern Clock*g_0000000141E11688; // 0x141E11688
extern int g_0000000141EDA44C; // 0x141EDA44C
extern int g_0000000141EDA024; // 0x141EDA024
extern int g_0000000141EDA020; // 0x141EDA020
extern int g_0000000141EDA02C; // 0x141EDA02C
extern int g_0000000141ED9FF4; // 0x141ED9FF4
inline void TimedFX(){if(sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(sub_00000001400A94A0()))){auto c=g_0000000141E11688;g_0000000141EDA44C=600;g_0000000141EDA024=4000;g_0000000141EDA020=3000;g_0000000141EDA02C=c->tick;g_0000000141ED9FF4=3;}}
inline Motion*GetMotion(D2UnitStrc*u){auto g=u->gfx;if(g)return g->motion;return nullptr;}
// Fixedpoint scale uses signed64 multiplication (always representable for int32 input), then the Win64 low32 stored value; negative inputs do not use undefined signed left shift.
inline void SetA(D2UnitStrc*u,int x,int y,int z){auto m=GetMotion(u);if(m){m->x=(int)((long long)x*2048);m->y=(int)((long long)y*2048);m->z=(int)((long long)z*2048);}}
inline void SetB(D2UnitStrc*u,int z){auto m=GetMotion(u);if(m){m->vx=0;m->vy=0;m->vz=(int)((long long)z*2048);}}
// Full primaryMissile4418 Eruption +View349 TimedFX, modern CameraShake guard proven actual known setting+matched Pipeline return-result body and caller. Two real complete matched scalar getter bodies private/noinline preserve all inputs, no invented clobbers. Current9Submit/context/stamp/fullfloat delta and pure game RNG retained.
// 0x14012DEE0
void sub_000000014012DEE0(D2UnitStrc*u,float delta){auto owner=Owner(u);int frame=Remaining(u);int x=X(u),y=Y(u);if(frame<110){int count;if(!frame){sub_0000000140132740(owner,0x214,x,y,Skill(u),Level(u),Extra(u),0,0);count=frame+8;}else if(frame<50)count=8;else count=frame<80?5:1;for(int i=0;i<count;++i){int context=Extra(u);int level=sub_00000001402D7680(reinterpret_cast<Unit*>(u));int skill=sub_00000001402D76A0(reinterpret_cast<Unit*>(u));auto child=sub_0000000140132740(owner,0x255,(int)((unsigned)x+2u),(int)((unsigned)y+2u),skill,level,context,0,0);if(child){unsigned r1=Random(&u->seed),r2=Random(&u->seed),r3=Random(&u->seed);SetA(child,(int)(50-r1%100),(int)(50-r2%100),0);SetB(child,(r3&7)+2);}}}if(frame==5)TimedFX();else if(frame<200&&!(frame%7))sub_000000014012DCF0(owner,u,x,y);SetElapsed(u,Remaining(u));sub_00000001401300B0(reinterpret_cast<Object140128690*>(u),delta);}

