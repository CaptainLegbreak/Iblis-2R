#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;char gap1C[0x14];int targetX,targetY;};
struct sub_0000000140098180_State;
struct Path;struct Gfx;
struct Object140128690{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_0000000140116E40 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious;char gap64[0x14];Gfx*gfx;char gap80[0x28];sub_0000000140098180_State*light;char gapB0[0x74];unsigned flags,flagsEx;int extra;char gap130[0x8D];unsigned char version;};
struct Record_1400DD730{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2,p3,p4;char gap90[0xCD];unsigned char initSteps;char gap15E[0x4B];unsigned char start,stop;};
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
inline int*TargetXValue(Object140128690*u){if(!u||u->type!=3||!u->data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data)+0x30);}
inline int*TargetYValue(Object140128690*u){if(!u||u->type!=3||!u->data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(u->data)+0x34);}
inline int TargetX(Object140128690*u){auto p=TargetXValue(u);if(p)return *p;return 0;}
inline int TargetY(Object140128690*u){auto p=TargetYValue(u);if(p)return *p;return 0;}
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
struct Record_1401B7560{char a0[0x84];int auraRange;char a88[0x108];int calc0,calc1,calc2,calc3;char a1A0[0x14C];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
D2UnitStrc*sub_0000000140132930(D2UnitStrc*,int,int,int,int,int,int,int,int,int); // 0x140132930
inline int Evaluate(unsigned char v,D2UnitStrc*u,int calc,int skill,int level){return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),calc,skill,level);}
inline Seed_0000000140116E40*UnitSeed(Object140128690*u){D2_ASSERT(u);return &u->seed;}
__forceinline unsigned Random(Seed_0000000140116E40*s){unsigned long long value=s->nHighSeed+0x6AC690C5ll*s->nLowSeed;s->nLowSeed=(unsigned)value;s->nHighSeed=(unsigned)(value>>32);return(unsigned)value;}
__forceinline unsigned Limited(Seed_0000000140116E40*s,int n){if(n<=0)return 0;if((n-1)&n)return Random(s)%(unsigned)n;return Random(s)&(unsigned)(n-1);}
inline const int& Max(const int&a,const int&b){return a<b?b:a;}
inline int Add(int a,int b){return(int)((unsigned)a+(unsigned)b);}inline int Sub(int a,int b){return(int)((unsigned)a-(unsigned)b);}
struct D2ActiveRoomStrc;struct Room_1402AB0A0;
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
unsigned short sub_00000001402AB0A0(Room_1402AB0A0*,int,int,int); // 0x1402AB0A0
// Full primary Missile2523 SeededSpawn. Actual modern flags2001/context/elapsed field, full Formula/version and Collision APIs preserved, ordinary MarkDead only flag10000 publication. Wrapped32 coordinate/range intermediates define actual low32 math.
// 0x1401202E0
void sub_00000001401202E0(Object140128690*u,float delta){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400DD730(v,(int)id);if(!row||row->sub0<0){Default(u);return;}auto owner=Owner(u);if(!owner){Default(u);return;}auto room=UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(u));if(!room){Default(u);return;}int skill=Skill(u);auto sr=sub_000000014006CD90(v,skill);if(!sr){Default(u);return;}int level=Level(u);int rangeCalc=sr->calc0;int range=Evaluate(v,Owner(u),rangeCalc,skill,level);int periodCalc=sr->calc1;int period=Evaluate(v,Owner(u),periodCalc,skill,level);if(period<1)period=1;int elapsed=Remaining(u);if(elapsed%period){sub_00000001401300B0(u,delta);return;}auto seed=UnitSeed(u);seed->nLowSeed=(unsigned)Add(X(u),elapsed);seed->nHighSeed=666;range=Sub(range,1);int bound=(int)((unsigned)range*2u);int x=Sub((int)Limited(seed,bound),range);x=Add(x,X(u));int y=Sub((int)Limited(seed,bound),range);y=Add(y,Y(u));if(!sub_00000001402AB0A0(reinterpret_cast<Room_1402AB0A0*>(room),x,y,0x45)){D2MissileStrc p={};p.flags=0x2001;p.owner=owner;p.skill=Skill(u);p.level=Level(u);p.castId=Extra(u);p.missile=row->sub0;p.x=x;p.y=y;auto child=reinterpret_cast<Object140128690*>(sub_00000001401316E0(&p,0));if(child)child->flags|=0x10000;if(row->sub1>=0){p.missile=row->sub1;sub_00000001401316E0(&p,0);}SetElapsed(u,Remaining(u));}sub_00000001401300B0(u,delta);}

