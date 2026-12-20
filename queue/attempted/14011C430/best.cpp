// Non-original fixed-point copy view: (signedz>>11)*2048 equals cleared low11 bits for every32-bit z under actual MSVC arithmetic shift; no extra reads/uses or arbitrary mask.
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
struct D2UnitStrc;struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==152,"actual descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct Unit_14006EC60;struct Unit;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
inline D2UnitStrc*Owner(Object140128690*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));}
inline int Skill(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline int Extra(Object140128690*u){if(!u)return -1;return u->extra;}
__forceinline int X(Object140128690*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Object140128690*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
inline Path*Dynamic(Object140128690*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int Entered(Path*p){if(p)return p->flags&8;return 0;}
inline int*TargetXValue(Object140128690*u){if(!u||u->type!=3||!u->data)return nullptr;return &u->data->targetX;}
inline int*TargetYValue(Object140128690*u){if(!u||u->type!=3||!u->data)return nullptr;return &u->data->targetY;}
inline int TargetX(Object140128690*u){auto p=TargetXValue(u);if(p)return *p;return 0;}
inline int TargetY(Object140128690*u){auto p=TargetYValue(u);if(p)return *p;return 0;}
inline void SetTargetX(Object140128690*u,int n){auto p=TargetXValue(u);if(p)*p=n;}
inline void SetTargetY(Object140128690*u,int n){auto p=TargetYValue(u);if(p)*p=n;}
__forceinline unsigned long long Random(Seed_0000000140116E40*s){unsigned long long n=0x6AC690C5ull*s->nLowSeed+s->nHighSeed;s->nLowSeed=(unsigned)n;s->nHighSeed=(unsigned)(n>>32);return n;}
__forceinline unsigned Limited(Seed_0000000140116E40*s,int max){if(max<=0)return 0;if((max-1)&max)return (unsigned)Random(s)%max;return (unsigned)Random(s)&(max-1);}
inline int FixedMotionZ(Object140128690*u){auto g=u->gfx;if(g&&g->motion)return (int)((unsigned)g->motion->z&~2047u);return 0;}
inline void SetFixedMotion(Object140128690*u,int z){auto g=u->gfx;if(g&&g->motion){auto m=g->motion;m->x=0;m->y=0;m->z=z;}}
inline const int& Max(const int&a,const int&b){return a<b?b:a;}
inline void PathTarget(Object140128690*u,int x,int y){D2_ASSERT(u->type!=5);auto p=u->path;if(p){p->targetX=(unsigned short)x;p->targetY=(unsigned short)y;p->target=nullptr;}}
int sub_000000014026B2A0(Path*,Object140128690*,int,int); // 0x14026B2A0
// Full primary Missile.cpp2327. Modern initializer70=5 and initArg74=actual UNIT GUID8 replace classic raw callback/pointer, explicitly local version change. Actual frameelapsed/delta and4path slots retained.
// Wrapped32 arithmetic avoids signed-overflow assumptions in rotation/scaling, with actual signed /4 truncation.
// 0x14011C430
void sub_000000014011C430(Object140128690*u,float delta){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400DD730(v,(int)id);if(!row){Default(u);return;}auto owner=Owner(u);if(owner){if(row->sub0>=0&&Entered(Dynamic(u))){D2MissileStrc p={};p.owner=owner;p.origin=reinterpret_cast<D2UnitStrc*>(u);p.skill=Skill(u);p.level=Level(u);p.castId=Extra(u);p.missile=row->sub0;p.initializer=5;p.initArg=u->id;auto made=reinterpret_cast<Object140128690*>(sub_00000001401316E0(&p,0));if(made)SetFixedMotion(made,FixedMotionZ(u));SetElapsed(u,Remaining(u));}int period=Max(row->p0,1);if(!(Remaining(u)%period)){int a=TargetX(u),b=TargetY(u),ox,oy;D2_ASSERT(u);if(Random(&u->seed)&1){ox=(int)((unsigned)a-(unsigned)b);oy=(int)((unsigned)b+(unsigned)a);}else{ox=(int)((unsigned)b+(unsigned)a);oy=(int)((unsigned)b-(unsigned)a);}ox=(int)(3u*(unsigned)ox)/4;oy=(int)(3u*(unsigned)oy)/4;if(ox||oy){int finalY=(int)((unsigned)Y(u)+(unsigned)oy);int finalX=(int)((unsigned)X(u)+(unsigned)ox);PathTarget(u,finalX,finalY);sub_000000014026B2A0(Dynamic(u),u,0,1);}SetTargetX(u,ox);SetTargetY(u,oy);SetElapsed(u,Remaining(u));}}sub_00000001401300B0(u,delta);}
