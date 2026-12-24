#include "D2Assert.h"
struct Seed_00000001400F5E10{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;char gap1C[0x14];int targetX,targetY;};
struct sub_0000000140087B30_State;
struct Path;struct Gfx;
struct Object140107760{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_00000001400F5E10 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious;char gap64[0x14];Gfx*gfx;char gap80[0x28];sub_0000000140087B30_State*light;char gapB0[0x74];unsigned flags,flagsEx;int extra;char gap130[0x8D];unsigned char version;};
struct Record_1400C5F30{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x18];int param0;char gap60[0x1C];int p0,p1,p2;char gap88[0xD5];unsigned char initSteps;char gap15E[0x4B];unsigned char start,stop;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
void sub_000000014010EBA0(Object140107760*,float); // 0x14010EBA0
struct Unit_000000014010F610;
void*sub_000000014011C0A0(Unit_000000014010F610*,int); // 0x14011C0A0
void sub_00000001400EE480(void*,Unit_000000014010F610*,int); // 0x1400EE480
void sub_0000000140087B30(sub_0000000140087B30_State*); // 0x140087B30
void sub_0000000140067750(int,int); // 0x140067750
void sub_0000000140067700(unsigned,int); // 0x140067700
// iblis: differs complete primary CUNIT_RemoveClientSideUnit takes DWORD UnitType; actual retail caller passes MOV EDX,dword unit.type, retaining all32 input bits instead of the registry low-byte view.
extern "C" float ceilf(float); // 0x141518C38
inline sub_0000000140087B30_State* ResetLight(Object140107760*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/light/registry APIs; no downstream bodies reconstructed.
__forceinline void Default(Object140107760*u){if(!u)return;auto row=sub_00000001400C5F30(u->version,u->classId);if(row&&row->sound>=0){auto sound=sub_000000014011C0A0(reinterpret_cast<Unit_000000014010F610*>(u),row->sound);if(sound)sub_00000001400EE480(sound,reinterpret_cast<Unit_000000014010F610*>(u),0);}auto light=ResetLight(u);if(light)sub_0000000140087B30(light);if(u->flags&0x200000)sub_0000000140067750(u->id,u->type);else sub_0000000140067700(u->id,u->type);}
inline int UnitType(Object140107760*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(Object140107760*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(Object140107760*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
inline void SetElapsed(Object140107760*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Path{union{unsigned precisionX;struct{unsigned short fracX,x;};};union{unsigned precisionY;struct{unsigned short fracY,y;};};char gap8[8];union{int staticX;struct{unsigned short targetX,targetY;};};int staticY;char gap18[0x30];unsigned flags;char gap4C[0x24];Object140107760*target;char gap78[8];float direction,newDirection;};
struct Motion{int unused,x,y,z;};struct Gfx{char gap[0x448];Motion*motion;};
struct D2UnitStrc;struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==152,"actual descriptor");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
struct Unit_140067500;struct Unit;
Unit*sub_0000000140067500(Unit_140067500*); // 0x140067500
inline D2UnitStrc*Owner(Object140107760*u){return reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));}
inline int Skill(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline int Extra(Object140107760*u){if(!u)return -1;return u->extra;}
__forceinline int X(Object140107760*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Object140107760*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
inline Path*Dynamic(Object140107760*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int Entered(Path*p){if(p)return p->flags&8;return 0;}
inline int*TargetXValue(Object140107760*u){if(!u||u->type!=3||!u->data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data)+0x30);}
inline int*TargetYValue(Object140107760*u){if(!u||u->type!=3||!u->data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data)+0x34);}
inline int TargetX(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;auto p=reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+0x30);if(p)return *p;}return 0;}
inline int TargetY(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;auto p=reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+0x34);if(p)return *p;}return 0;}
inline void SetTargetX(Object140107760*u,int n){auto p=TargetXValue(u);if(p)*p=n;}
inline void SetTargetY(Object140107760*u,int n){auto p=TargetYValue(u);if(p)*p=n;}
struct Unit_140237420;int sub_0000000140237420(Unit_140237420*); // 0x140237420
int sub_00000001402374A0(D2UnitStrc*); // 0x1402374A0
inline float Direction(Path*p){if(!p)return 0;return p->direction;}
inline void SetDirection(Path*p,unsigned char direction){if(p){const unsigned masked=direction&63u;float value=float(masked);p->direction=value;p->newDirection=value;}}
inline void PrecisionX(Object140107760*u,int n){D2_ASSERT(u->type!=5);u->path->precisionX=(unsigned)n;}
inline void PrecisionY(Object140107760*u,int n){D2_ASSERT(u->type!=5);u->path->precisionY=(unsigned)n;}
inline int MotionZ(Object140107760*u){auto g=u->gfx;if(g&&g->motion)return g->motion->z>>11;return 0;}
// Source GfxUtil2159 shifts fixed-point input11 bits; unsigned intermediate defines the same Win64 stored bits for negative values without signed-left-shift UB.
inline void SetMotion(Object140107760*u,int z){const unsigned fixed=(unsigned)z<<11;auto g=u->gfx;if(g&&g->motion){auto m=g->motion;m->x=0;m->y=0;m->z=(int)fixed;}}
int sub_0000000140224420(Path*,Object140107760*,int,int); // 0x140224420
inline Seed_00000001400F5E10* UnitSeed(Object140107760*u){D2_ASSERT(u);return &u->seed;}
inline unsigned Random(Seed_00000001400F5E10*s){unsigned long long n=s->nHighSeed+0x6AC690C5ll*s->nLowSeed;s->nLowSeed=(unsigned)n;s->nHighSeed=(unsigned)(n>>32);return(unsigned)n;}
inline void PathTarget(Object140107760*u,int x,int y){D2_ASSERT(u->type!=5);auto p=u->path;if(p){p->targetX=(unsigned short)x;p->targetY=(unsigned short)y;p->target=nullptr;}}
inline int Add32(int a,int b){return(int)((unsigned)a+(unsigned)b);}inline int Sub32(int a,int b){return(int)((unsigned)a-(unsigned)b);}inline int Scale(int a){return(int)((unsigned)a*3u)/4;}
void sub_000000014010F610(Unit_000000014010F610*); // 0x14010F610
// Full primary Missile7145 ZigZag, modern four-input CalcPath and elapsed stamp. Defined Win64 integer-address Seed projection retains actual adjusted-null guard without null-derived pointer arithmetic; no invented constraints. InitialDefault inline, seed-address failure uses existing real exported Default API as this retail caller does.
// 0x1401016C0
void sub_00000001401016C0(Object140107760*u,float delta){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400C5F30(v,(int)id);if(!row){Default(u);return;}int period=row->param0;if(period<1)period=1;if(Remaining(u)%period){sub_000000014010EBA0(u,delta);return;}D2_ASSERT(u);const auto seedAddress=reinterpret_cast<unsigned long long>(u)+0x28;if(!seedAddress){sub_000000014010F610(reinterpret_cast<Unit_000000014010F610*>(u));return;}auto seed=&u->seed;seed->nLowSeed=(unsigned)TargetX(u);seed->nHighSeed=666;unsigned packed=(unsigned)TargetY(u);int px=(short)packed,py=(short)(packed>>16);int sx,sy;if(Random(seed)&1){sx=px;sy=-py;}else{sx=-px;sy=py;}int nx=(sy+4*px)/4,ny=(sx+4*py)/4;if(!nx)nx=1;if(!ny)ny=1;int finalY=Add32(ny,Y(u));int finalX=Add32(nx,X(u));PathTarget(u,finalX,finalY);sub_0000000140224420(Dynamic(u),u,0,1);SetTargetX(u,(int)seed->nLowSeed);unsigned short ox=(unsigned short)nx,oy=(unsigned short)ny;SetTargetY(u,(int)((unsigned)ox+((unsigned)oy<<16)));SetElapsed(u,Remaining(u));sub_000000014010EBA0(u,delta);}


