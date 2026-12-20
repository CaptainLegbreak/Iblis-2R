#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;char gap1C[0x14];int targetX,targetY;};
struct sub_0000000140098180_State;
struct Path;struct Gfx;
struct Object140128690{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_0000000140116E40 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious;char gap64[0x14];Gfx*gfx;char gap80[0x28];sub_0000000140098180_State*light;char gapB0[0x74];unsigned flags,flagsEx;int extra;char gap130[0x8D];unsigned char version;};
struct Record_1400DD730{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2;char gap88[0xD5];unsigned char initSteps;char gap15E[0x4B];unsigned char start,stop;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
void sub_00000001401300B0(Object140128690*,float); // 0x1401300B0
struct Unit_0000000140130B20;
void*sub_00000001401414C0(Unit_0000000140130B20*,int); // 0x1401414C0
void sub_000000014010D840(void*,Unit_0000000140130B20*,int); // 0x14010D840
void sub_0000000140098180(sub_0000000140098180_State*); // 0x140098180
void sub_000000014006EEE0(int,int); // 0x14006EEE0
void sub_000000014006EE70(unsigned,int); // 0x14006EE70
// iblis: differs complete primary CUNIT_RemoveClientSideUnit takes DWORD UnitType; actual retail caller passes MOV EDX,dword unit.type, retaining all32 input bits instead of the registry low-byte view.
extern "C" float ceilf(float); // 0x1415A72F8
inline sub_0000000140098180_State* ResetLight(Object140128690*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/light/registry APIs; no downstream bodies reconstructed.
__forceinline void Default(Object140128690*u){if(!u)return;auto row=sub_00000001400DD730(u->version,u->classId);if(row&&row->sound>=0){auto sound=sub_00000001401414C0(reinterpret_cast<Unit_0000000140130B20*>(u),row->sound);if(sound)sub_000000014010D840(sound,reinterpret_cast<Unit_0000000140130B20*>(u),0);}auto light=ResetLight(u);if(light)sub_0000000140098180(light);if(u->flags&0x200000)sub_000000014006EEE0(u->id,u->type);else sub_000000014006EE70(u->id,u->type);}
inline int UnitType(Object140128690*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(Object140128690*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(Object140128690*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
inline void SetElapsed(Object140128690*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Path{union{unsigned precisionX;struct{unsigned short fracX,x;};};union{unsigned precisionY;struct{unsigned short fracY,y;};};char gap8[8];union{int staticX;struct{unsigned short targetX,targetY;};};int staticY;char gap18[0x30];unsigned flags;char gap4C[0x24];Object140128690*target;char gap78[8];float direction,newDirection;};
struct Motion{int unused,x,y,z;};struct Gfx{char gap[0x448];Motion*motion;};
struct D2UnitStrc;struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;int input9=0;char payload7C[0x10];bool unknown8C=false;int unknown90=0;};
static_assert(sizeof(D2MissileStrc)==152,"actual descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct Unit_14006EC60;struct Unit;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
inline D2UnitStrc*Owner(Object140128690*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));}
inline int Skill(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline int Extra(Object140128690*u){if(!u)return -1;return u->extra;}
inline int PATH_GetXPosition(Path*p){D2_ASSERT(p);return p->x;}
__forceinline int X(const Object140128690*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PATH_GetXPosition(u->path);return 0;}}
inline int PATH_GetYPosition(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int Y(const Object140128690*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PATH_GetYPosition(u->path);return 0;}}
inline Path*Dynamic(Object140128690*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int Entered(Path*p){if(p)return p->flags&8;return 0;}
inline int*TargetXValue(Object140128690*u){if(!u||u->type!=3||!u->data)return nullptr;return &u->data->targetX;}
inline int*TargetYValue(Object140128690*u){if(!u||u->type!=3||!u->data)return nullptr;return &u->data->targetY;}
inline int TargetX(Object140128690*u){auto p=TargetXValue(u);if(p)return *p;return 0;}
inline int TargetY(Object140128690*u){auto p=TargetYValue(u);if(p)return *p;return 0;}
inline void SetTargetX(Object140128690*u,int n){auto p=TargetXValue(u);if(p)*p=n;}
inline void SetTargetY(Object140128690*u,int n){auto p=TargetYValue(u);if(p)*p=n;}
// Supported3BD340 Stamp hierarchy; no oldfileline asserts added at these currentretailcallers; actual callerFOG inventories preserved.
__forceinline void Stamp(Object140128690*u){const int elapsed=Remaining(u);if(u&&UnitType(u)==3){auto d=u->data;if(d)d->elapsed=elapsed;}}
inline unsigned RollFrom(const Seed_0000000140116E40*src,Seed_0000000140116E40*dst){unsigned long long n=src->nHighSeed+0x6AC690C5ull*src->nLowSeed;dst->nLowSeed=(unsigned)n;dst->nHighSeed=(unsigned)(n>>32);return (unsigned)n;}
inline unsigned RollLow(Seed_0000000140116E40*s){unsigned long long n=s->nHighSeed+0x6AC690C5ull*s->nLowSeed;s->nLowSeed=(unsigned)n;s->nHighSeed=(unsigned)(n>>32);return (unsigned)n;}
extern "C" void* memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
// Actual supported DMI fields78/8C/90 from refs/d2r93847/unpaired/1404587A0.cpp; native55 independently proves construction before condition. No extra scratch/frame fields.
// FullprimaryMissile7441 +exacttemporary-seed helpers5044/5052; actual current missile constant0x21E (AncientDeathCloud role), floatdelta/Stamp onlyspawn path. No RNG state shortcut: firsttwo draws use temporary then commitHIGH/LOW in actualsourceorder.
// 0x14012E240
void sub_000000014012E240(Object140128690*u,float delta){D2MissileStrc p;const int frames=Remaining(u);if(frames-frames/3*3==0){D2_ASSERT(u);auto*seed=&u->seed;Seed_0000000140116E40 temp;int ox=(int)(RollFrom(seed,&temp)%20u-10u);unsigned roll=RollLow(&temp);seed->nHighSeed=temp.nHighSeed;seed->nLowSeed=temp.nLowSeed;int oy=(int)(roll%20u-10u);int x=(int)((unsigned)X(u)+(RollLow(seed)&1u)-1u);int y=(int)((unsigned)Y(u)+(RollLow(seed)&1u)-1u);memset(&p,0,sizeof p);p.flags=0x21;p.owner=Owner(u);p.x=x;p.y=y;p.targetX=(int)((unsigned)x+(unsigned)ox);p.targetY=(int)((unsigned)y+(unsigned)oy);p.skill=Skill(u);p.level=Level(u);p.castId=Extra(u);p.missile=0x21E;sub_00000001401316E0(&p,0);Stamp(u);}sub_00000001401300B0(u,delta);}
