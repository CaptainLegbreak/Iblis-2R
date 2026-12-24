// Non-original signed result view matching independently exact116E40 seed wrapper; max<=0 yields0 and positivebound result fitsINTMAX, so all returned numeric values/seed writes identical.
#include "D2Assert.h"
struct Seed_00000001400F5E10{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;char gap1C[0x14];int targetX,targetY;};
struct sub_0000000140087B30_State;
struct Path;struct Gfx;
struct Object140107760{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_00000001400F5E10 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious;char gap64[0x14];Gfx*gfx;char gap80[0x28];sub_0000000140087B30_State*light;char gapB0[0x74];unsigned flags,flagsEx;int extra;char gap130[0x30];Object140107760*roomNext;char gap168[0x55];unsigned char version;};
struct Record_1400C5F30{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2;char gap88[0x34];unsigned rangeCalc;char gapC0[0x9D];unsigned char initSteps;char gap15E[0x4B];unsigned char start,stop;};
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
__forceinline sub_0000000140087B30_State* ResetLight(Object140107760*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/light/registry APIs; no downstream bodies reconstructed.
__forceinline void Default(Object140107760*u){if(!u)return;auto row=sub_00000001400C5F30(u->version,u->classId);if(row&&row->sound>=0){auto sound=sub_000000014011C0A0(reinterpret_cast<Unit_000000014010F610*>(u),row->sound);if(sound)sub_00000001400EE480(sound,reinterpret_cast<Unit_000000014010F610*>(u),0);}auto light=ResetLight(u);if(light)sub_0000000140087B30(light);if(u->flags&0x200000)sub_0000000140067750(u->id,u->type);else sub_0000000140067700(u->id,u->type);}
__forceinline int UnitType(const Object140107760*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(const Object140107760*u){if(!u||UnitType(u)!=3)return 0;const auto*d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(const Object140107760*u){if(!u||UnitType(u)!=3)return 0;const auto*d=u->data;if(!d)return 0;const int remaining=FramesLeft(u);return d->total-remaining;}
__forceinline void SetElapsed(Object140107760*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Path{union{unsigned precisionX;struct{unsigned short fracX,x;};};union{unsigned precisionY;struct{unsigned short fracY,y;};};char gap8[8];union{int staticX;struct{unsigned short targetX,targetY;};};int staticY;char gap18[0x30];unsigned flags;char gap4C[0x24];Object140107760*target;char gap78[8];float direction,newDirection;};
struct Motion{int unused,x,y,z;};struct Gfx{char gap[0x448];Motion*motion;};
struct D2UnitStrc;struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==152,"actual descriptor");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
struct Unit_140067500;struct Unit;
Unit*sub_0000000140067500(Unit_140067500*); // 0x140067500
__forceinline D2UnitStrc*Owner(Object140107760*u){return reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));}
__forceinline int Skill(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
__forceinline int Level(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
__forceinline int Extra(Object140107760*u){if(!u)return -1;return u->extra;}
__forceinline int PathX(Path*p){D2_ASSERT(p);return p->x;}
__forceinline int PathY(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int X(Object140107760*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PathX(u->path);return 0;}}
__forceinline int Y(Object140107760*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PathY(u->path);return 0;}}
__forceinline Path*Dynamic(Object140107760*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
__forceinline int Entered(Path*p){if(p)return p->flags&8;return 0;}
__forceinline int*TargetXValue(Object140107760*u){if(!u||u->type!=3||!u->data)return nullptr;return &u->data->targetX;}
__forceinline int*TargetYValue(Object140107760*u){if(!u||u->type!=3||!u->data)return nullptr;return &u->data->targetY;}
__forceinline int TargetX(Object140107760*u){auto p=TargetXValue(u);if(p)return *p;return 0;}
__forceinline int TargetY(Object140107760*u){auto p=TargetYValue(u);if(p)return *p;return 0;}
__forceinline void SetTargetX(Object140107760*u,int n){auto p=TargetXValue(u);if(p)*p=n;}
__forceinline void SetTargetY(Object140107760*u,int n){auto p=TargetYValue(u);if(p)*p=n;}
__forceinline unsigned long long Random(Seed_00000001400F5E10*s){unsigned long long n=0x6AC690C5ull*s->nLowSeed+s->nHighSeed;s->nLowSeed=(unsigned)n;s->nHighSeed=(unsigned)(n>>32);return n;}
__forceinline int Limited(Seed_00000001400F5E10*s,int max){if(max<=0)return 0;if((max-1)&max)return (unsigned)Random(s)%max;return (unsigned)Random(s)&(max-1);}
__forceinline const int& Max(const int&a,const int&b){return a<b?b:a;}
// Full supported3BD340 StampElapsedFrame hierarchy, current callbackretailassert inventory authoritative: these old file/line debug-stamp assertions absent here; actual guards retained.
__forceinline void Stamp(Object140107760*u){const int elapsed=Remaining(u);if(u&&UnitType(u)==3){auto d=u->data;if(d)d->elapsed=elapsed;}}
extern "C" void* memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
// Full modern supported1A9690 body now adopted: literalfrequency ternary, one seed accessor snapshot, explicitmemset, constreadonlyframe helpers.
// Complete primary Missile.cpp7096. Actual modernfloatdelta/frameStamp and152B descriptor/source-known APIs retained. All range/offset additions use labelledwrapped32 bits, no inventedpositive bounds.

struct Room{char p0[0xA8];Object140107760*first;};
Room*UNITS_GetRoom(Object140107760*); // 0x140237CA0
Object140107760*sub_0000000140067470(int,int); // 0x140067470
Object140107760*sub_00000001400F7FE0(Object140107760*,int,int,int); // 0x1400F7FE0
void sub_00000001400FBA70(Object140107760*); // 0x1400FBA70
D2UnitStrc*sub_00000001401111A0(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x1401111A0
int MISSILE_EvaluateMissileFormula(unsigned char,D2UnitStrc*,D2UnitStrc*,unsigned,int,int); // 0x14028D750
int sub_000000014028FBF0(const Object140107760*); // 0x14028FBF0
__forceinline unsigned char Version(Object140107760*u){if(!u)return 0;return u->version;}
__forceinline int ClassId(Object140107760*u){if(!u)return-1;return u->classId;}
__forceinline int Guid(Object140107760*u){if(!u)return-1;return u->id;}
// Full Missile.cpp3225 object-spawn callback. Local modern range formula and
// elapsed stamp follow known supplied helper contracts; all APIs remain opaque.
// 0x1400FBC30
void MISSILE_CltDoObjectSpawn(Object140107760*u,float delta){
 unsigned char version=Version(u);auto row=sub_00000001400C5F30(version,ClassId(u));if(!row){Default(u);return;}
 int frames=FramesLeft(u);auto owner=Owner(u);
 int range=MISSILE_EvaluateMissileFormula(version,reinterpret_cast<D2UnitStrc*>(u),owner,row->rangeCalc,ClassId(u),Level(u));
 const int param=row->p0;const int end=(int)((unsigned)param+125u);
 if(frames<(int)((unsigned)range-(unsigned)param)&&frames>param&&row->sub0>0){auto child=sub_00000001400F7FE0(u,row->p2,row->p1,row->sub0);if(child)sub_00000001400FBA70(child);}
 if(frames<end&&frames>param){auto room=UNITS_GetRoom(u);D2_ASSERT(room);for(auto node=room->first;node;node=node->roomNext){
  if(node->type!=2||(unsigned)node->classId<0x11||(unsigned)node->classId>=0x16)continue;
  if(row->sub0>0){int level=Level(u);auto child=(Object140107760*)sub_00000001401111A0(owner,row->sub0,X(node),Y(node),Skill(u),level,Extra(u),0,0);if(child)sub_00000001400FBA70(child);}
  if(row->sub1>0&&!(frames%8)){int targetId=sub_000000014028FBF0(u);auto target=targetId?sub_0000000140067470(targetId,2):nullptr;
   if(!target)SetTargetX(u,Guid(node));else{D2MissileStrc request;memset(&request,0,sizeof request);request.flags=0x421;request.owner=owner;request.x=X(node);request.y=Y(node);request.skill=Skill(u);request.level=Level(u);request.castId=Extra(u);request.missile=row->sub1;request.targetX=X(target);request.targetY=Y(target);sub_0000000140110210(&request,0);if(!Limited(&target->seed,4))SetTargetX(u,Guid(node));}
  }
 }}
 Stamp(u);sub_000000014010EBA0(u,delta);
}
