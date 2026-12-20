#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;char gap1C[0x14];int targetX,targetY;};
struct sub_0000000140098180_State;
struct Path;struct Gfx;
struct Object140128690{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_0000000140116E40 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious,totalFrames;short speed;char gap6A[0xE];Gfx*gfx;char gap80[0x28];sub_0000000140098180_State*light;char gapB0[0x74];unsigned flags,flagsEx;int extra;char gap130[0x8D];unsigned char version;};
struct Record_1400DD730{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2;char gap88[0xD5];unsigned char initSteps;char gap15E[0x4B];unsigned char start,stop;char gap1AB[9];unsigned char requireTarget;};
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
struct Path{union{unsigned precisionX;struct{unsigned short fracX,x;};};union{unsigned precisionY;struct{unsigned short fracY,y;};};char gap8[8];union{int staticX;struct{unsigned short targetX,targetY;};};int staticY;char gap18[0x30];unsigned flags;char gap4C[4];int pathType,previousType;char gap58[0x18];Object140128690*target;char gap78[8];float direction,newDirection;char gap88[0x3C];int dirOffset;};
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
inline int*TargetXValue(Object140128690*u){if(!u||u->type!=3||!u->data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data)+0x30);}
inline int*TargetYValue(Object140128690*u){if(!u||u->type!=3||!u->data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data)+0x34);}
inline int TargetX(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;auto p=reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+0x30);if(p)return *p;}return 0;}
inline int TargetY(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;auto p=reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+0x34);if(p)return *p;}return 0;}
inline void SetTargetX(Object140128690*u,int n){auto p=TargetXValue(u);if(p)*p=n;}
inline void SetTargetY(Object140128690*u,int n){auto p=TargetYValue(u);if(p)*p=n;}
struct Unit_14027E370;int sub_000000014027E370(Unit_14027E370*); // 0x14027E370
int sub_000000014027E3F0(D2UnitStrc*); // 0x14027E3F0
inline float Direction(Path*p){if(!p)return 0;return p->direction;}
inline void SetDirection(Path*p,unsigned char direction){if(p){const unsigned masked=direction&63u;float value=float(masked);p->direction=value;p->newDirection=value;}}
inline void PrecisionX(Object140128690*u,int n){D2_ASSERT(u->type!=5);u->path->precisionX=(unsigned)n;}
inline void PrecisionY(Object140128690*u,int n){D2_ASSERT(u->type!=5);u->path->precisionY=(unsigned)n;}
inline int MotionZ(Object140128690*u){auto g=u->gfx;if(g&&g->motion)return g->motion->z>>11;return 0;}
// Source GfxUtil2159 shifts fixed-point input11 bits; unsigned intermediate defines the same Win64 stored bits for negative values without signed-left-shift UB.
inline void SetMotion(Object140128690*u,int z){const unsigned fixed=(unsigned)z<<11;auto g=u->gfx;if(g&&g->motion){auto m=g->motion;m->x=0;m->y=0;m->z=(int)fixed;}}
int sub_000000014026B2A0(Path*,Object140128690*,int,int); // 0x14026B2A0
inline Seed_0000000140116E40* UnitSeed(Object140128690*u){D2_ASSERT(u);return &u->seed;}
inline unsigned Random(Seed_0000000140116E40*s){unsigned long long n=s->nHighSeed+0x6AC690C5ll*s->nLowSeed;s->nLowSeed=(unsigned)n;s->nHighSeed=(unsigned)(n>>32);return(unsigned)n;}
inline void PathTarget(Object140128690*u,int x,int y){D2_ASSERT(u->type!=5);auto p=u->path;if(p){p->targetX=(unsigned short)x;p->targetY=(unsigned short)y;p->target=nullptr;}}
inline int Add32(int a,int b){return(int)((unsigned)a+(unsigned)b);}inline int Sub32(int a,int b){return(int)((unsigned)a-(unsigned)b);}inline int Scale(int a){return(int)((unsigned)a*3u)/4;}
struct Unit_140119820;
bool sub_0000000140130EF0(Unit*,Unit*); // 0x140130EF0
void sub_0000000140131390(Unit_140119820*); // 0x140131390
void sub_000000014028DB20(void*,void*); // 0x14028DB20
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
inline int Type(Object140128690*u){return u?u->type:6;}
inline int Dead(Object140128690*u){if(u->flags&0x10000)return true;switch(Type(u)){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return u->flagsEx&0x4000000;}}
inline void Hit(Object140128690*u){if(!u||!(u->flags&0x200000))return;auto r=sub_00000001400DD730(u->version,u->classId);Owner(u);if(r&&(!r->requireTarget||sub_0000000140130EF0(reinterpret_cast<Unit*>(u),nullptr)))sub_0000000140131390(reinterpret_cast<Unit_140119820*>(u));}
inline void Advance(Object140128690*u,float delta){u->seqPrevious=u->seqCurrent;int amount=(int)(long long)(float(u->speed)*delta);u->seqCurrent=(int)((unsigned)u->seqCurrent+(unsigned)amount);if((int)((unsigned)u->seqCurrent+(unsigned)u->speed)>=u->totalFrames)u->flagsEx|=0x8000000;else u->flagsEx&=~0x8000000u;if(u->seqCurrent>=u->totalFrames)u->seqCurrent%=u->totalFrames;}
void sub_0000000140130B20(Unit_0000000140130B20*); // 0x140130B20
inline void OwnerStep(Object140128690*u,float delta){auto owner=reinterpret_cast<Object140128690*>(Owner(u));if(!owner){sub_0000000140130B20(reinterpret_cast<Unit_0000000140130B20*>(u));return;}if((unsigned)owner->type<=1u&&Dead(owner)){Hit(u);return;}sub_000000014028DB20(u,owner);Advance(u,delta);}
inline void SetPathType14(Path*p){p->pathType=14;p->flags=(p->flags&0xFFFE00FFu)|0x60000;p->dirOffset=0;D2_ASSERT(p->previousType!=11);D2_ASSERT(p->previousType!=8);}
void sub_0000000140130B20(Unit_0000000140130B20*); // 0x140130B20
// Current retail count comparison uses unsigned DWORD ordering; this is a local modern counter view, not a claim that classic signed Target accessors changed ABI.
// Full primary Missile4676 OwnerTarget +6839 OwnerStep, actual ordinary known Hit/nullTarget, RiderPath and Frame advancement source. Current PathType14 local fields/asserts from full primary Path1896 with modern mask, full CalcPath4 preserved. No opaque downstream implementation work.
// 0x140121EE0
void sub_0000000140121EE0(Object140128690*u,float delta){unsigned char v;int id;if(!u){v=0;id=-1;}else{v=u->version;id=u->classId;}auto row=sub_00000001400DD730(v,id);if(!row||row->sub0<0){Default(u);return;}auto owner=Owner(u);if(!owner){Default(u);return;}OwnerStep(u,delta);int x,y;if(sub_00000001401B7730(reinterpret_cast<Unit*>(owner),&x,&y)){unsigned count=(unsigned)TargetY(u);if(count<(unsigned)TargetX(u))SetTargetY(u,(int)(count+1u));D2MissileStrc p={};p.flags=0x20;p.owner=owner;p.origin=owner;p.targetX=x;p.targetY=y;p.skill=Skill(u);p.level=Level(u);p.castId=Extra(u);p.missile=row->sub0;auto child=reinterpret_cast<Object140128690*>(sub_00000001401316E0(&p,0));if(child){SetPathType14(Dynamic(child));sub_000000014026B2A0(Dynamic(child),child,0,1);}SetTargetY(u,0);SetElapsed(u,Remaining(u));sub_00000001401300B0(u,delta);}}


