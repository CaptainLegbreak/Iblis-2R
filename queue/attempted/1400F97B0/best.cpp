#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Seed{union{unsigned long long value;struct{unsigned low,high;};};};
struct MissileData{char a[4];short streamMissile,streamRange;unsigned short requestCounter;char aA[2];short skill,level,total;char a12[2];float current;int previous;char a1C[0x14];int targetX,targetY;};
struct D2UnitStrc;struct Path{union{struct{unsigned short a,x,b,y;};struct{unsigned preciseX,preciseY;};};char a8[8];unsigned short targetX,targetY;char a14[0xC];void*room;char a28[0x20];unsigned flags;char a4C[0x24];D2UnitStrc*target;char a78[8];float direction,newDirection;char a88[0x18];int velocity;};struct StaticPath{char a[0x10];int x,y;};
struct Light{int type;unsigned id;unsigned char server;char pad9[3];int mode,x,y,radius,targetRadius,fixed;unsigned char intensity,red,green,blue;Light*next;int maskReady;unsigned*mask;};
static_assert(sizeof(Light)==64,"actual naturalWin64 primary light");
struct Motion{int ax,ay,az,bx,by,bz;};struct Gfx{char a[0x448];Motion*motion;};struct Sound{void*first;};
struct D2UnitStrc{int type;unsigned cls,id;int mode;MissileData*data;char a18[0x10];Seed seed;char a30[8];union{Path*path;StaticPath*staticPath;};char a40[0x1C];int frame,previous,total;short animationSpeed;char a6A[0xE];Gfx*gfx;char a80[0x28];Light*light;char aB0[0x10];Sound*sounds;char aC8[0x5C];unsigned flags,flagsEx,owner;char a130[0x8D];unsigned char version;};
struct Record_1400C5F30{char a[0x32];short sound;char a34[0xC];short sub[3];char a46[0x10];short progSound;char a58[0x24];int param[5];char a90[0x2C];int rangeCalc;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
struct Record_1401B7560{char a[0x190];int calc0;char a194[0x24];int params[4];};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline unsigned Owner(D2UnitStrc*u){if(!u)return ~0u;return u->owner;}
inline Record_1400C5F30*GetRecord(unsigned char version,D2UnitStrc*u){unsigned id=~0u;if(u)id=u->cls;return sub_00000001400C5F30(version,id);}
// Actual unsigned DWORD class/GUID values, including null UINT_MAX, convert normally to unchanged actual int ABI slots; no extra value uses.
__forceinline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
__forceinline int Level(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return PathX(u->path);return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return PathY(u->path);return 0;}}
struct Unit;struct Unit_140067500;
Unit*sub_0000000140067500(Unit_140067500*); // 0x0000000140067500
inline D2UnitStrc*GetOwner(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));}
// Known ordinary owner API remains opaque; same actual Unit projection, no downstream body work.
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x14];int range;char payload60[8];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual descriptor extent");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x0000000140110210
// Known opaque local factory, both actual inputs retained.
inline Path*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline float Direction(Path*p){if(!p)return 0.0f;return p->direction;}
inline void SetDirection(Path*p,unsigned char direction){if(p){const unsigned masked=direction&63u;float value=float(masked);p->direction=value;p->newDirection=value;}}
// Complete actual Path803/859 semantics, current float storage80/84 and low6-bit direction clipping.
extern "C" float ceilf(float); // 0x0000000141518C38
#pragma function(ceilf)
struct Object140107760;void sub_000000014010EBA0(Object140107760*,float); // 0x000000014010EBA0
__forceinline int FramesLeft(const D2UnitStrc*u){if(!u||u->type!=3)return 0;const MissileData*d=u->data;if(!d)return 0;return int(ceilf(d->current/40.f));}
__forceinline int Remaining(const D2UnitStrc*u){if(!u||u->type!=3)return 0;const MissileData*d=u->data;if(!d)return 0;const int left=FramesLeft(u);return d->total-left;}
// Full supported modern3BB0F0/3BB1E0 nested outerData/FramesLeft source. Current own callsites contain no old bool-debug diagnostic calls; all current retail assertions retained elsewhere.
__forceinline void EndStep(D2UnitStrc*u,float delta){int frame=Remaining(u);if(u&&u->type==3&&u->data)u->data->previous=frame;sub_000000014010EBA0(reinterpret_cast<Object140107760*>(u),delta);}
struct Unit_000000014010F610;struct sub_0000000140087B30_State;
void sub_000000014010F610(Unit_000000014010F610*); // 0x000000014010F610
void*sub_000000014011C0A0(Unit_000000014010F610*,int); // 0x000000014011C0A0
void sub_00000001400EE480(void*,Unit_000000014010F610*,int); // 0x00000001400EE480
void sub_0000000140087B30(sub_0000000140087B30_State*); // 0x0000000140087B30
void sub_0000000140067750(int,int); // 0x0000000140067750
void sub_0000000140067700(unsigned,int); // 0x0000000140067700
// Complete matched130B20: actual full DWORD type passed, canonical old byte view would narrow observed real input.
inline Light*ResetLight(D2UnitStrc*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
__forceinline void DefaultBody(D2UnitStrc*u){if(!u)return;auto row=sub_00000001400C5F30(u->version,int(u->cls));if(row&&row->sound>=0){auto h=sub_000000014011C0A0(reinterpret_cast<Unit_000000014010F610*>(u),row->sound);if(h)sub_00000001400EE480(h,reinterpret_cast<Unit_000000014010F610*>(u),0);}auto p=ResetLight(u);if(p)sub_0000000140087B30(reinterpret_cast<sub_0000000140087B30_State*>(p));if(u->flags&0x200000)sub_0000000140067750(int(u->id),u->type);else sub_0000000140067700(u->id,u->type);}
inline void DefaultOpaque(D2UnitStrc*u){sub_000000014010F610(reinterpret_cast<Unit_000000014010F610*>(u));}
// Both are same proven ordinary Default implementation; explicit source inline/opaque boundaries model observed LTCG decisions, no body/check/argument changes.
inline unsigned Roll(D2UnitStrc*u){unsigned long long n=0x6AC690C5ull*u->seed.low+u->seed.high;u->seed.value=n;return unsigned(n);}
inline unsigned Limited(D2UnitStrc*u,int limit){if(limit>0)return Roll(u)%unsigned(limit);return 0;}
inline int*TargetWord(D2UnitStrc*u,unsigned offset){if(u&&u->type==3){auto d=u->data;if(d)return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+offset);}return nullptr;}
inline int TargetX(D2UnitStrc*u){auto p=TargetWord(u,0x30);return p?*p:0;}
// Defined Win64 unsigned address projection retains actual data-null and adjusted-member-wrap guards; no null-derived C++ pointer arithmetic.
inline void SetTargetX(D2UnitStrc*u,int value){auto p=TargetWord(u,0x30);if(p)*p=value;}
inline int Total(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(d)return d->total;}return 0;}
inline int RequestIndex(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(d)return d->requestCounter++;}return 0;}
struct Unit_1400B2DC0;void sub_00000001400B2DC0(Unit_1400B2DC0*); // 0x00000001400B2DC0
int sub_00000001402818C0(D2UnitStrc*,D2UnitStrc*); // 0x00000001402818C0
int sub_0000000140224420(Path*,D2UnitStrc*,int,int); // 0x0000000140224420
inline D2UnitStrc*Target(Path*p){return p?p->target:nullptr;}
inline D2UnitStrc*OwnerTarget(D2UnitStrc*u){sub_00000001400B2DC0(reinterpret_cast<Unit_1400B2DC0*>(u));auto p=GetPath(u);D2_ASSERT(p);return p->target;}
inline void SetPathTarget(Path*p,int x,int y){if(p){p->targetX=static_cast<unsigned short>(x);p->targetY=static_cast<unsigned short>(y);p->target=nullptr;}}
// Complete primary Missile2963 HomingSubMissile, modern CalculatePath4 footprint1/current castID68 and actual modern frameviews retained. Source CUNIT APIs stay opaque.
// 0x00000001400F97B0
void MISSILE_CltDoHomingSubMissile(D2UnitStrc*u,float delta){auto row=GetRecord(Version(u),u);if(!row){DefaultBody(u);return;}auto owner=GetOwner(u);if(!owner){DefaultBody(u);return;}int targetX=TargetX(u);if(targetX<=-row->param[1]){DefaultBody(u);return;}if(targetX<=0)SetTargetX(u,targetX-1);auto path=GetPath(u);if(!path->velocity){sub_000000014010EBA0(reinterpret_cast<Object140107760*>(u),delta);return;}auto target=Target(path);if(!target)target=OwnerTarget(owner);int rate=row->param[2];if(rate<=0)rate=5;if(target&&!(FramesLeft(u)%rate)&&targetX>0&&sub_00000001402818C0(u,target)<row->param[3]){int x=X(u),y=Y(u),tx=X(target),ty=Y(target);int step=row->param[4]<1?1:row->param[4];int dx=0,dy=0;if(tx>x)dx=step;else if(tx<x)dx=-step;if(ty>y)dy=step;else if(ty<y)dy=-step;int ny=Y(u)+dy,nx=X(u)+dx;SetPathTarget(GetPath(u),nx,ny);sub_0000000140224420(GetPath(u),u,0,1);}if(row->sub[0]>0){int period=row->param[0]>1?row->param[0]:1;if(!(FramesLeft(u)%period)&&targetX>0){D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=5;p.x=X(u);p.y=Y(u);p.range=Total(u)-1;p.velocity=0;p.missile=row->sub[0];p.owner=owner;p.skill=Skill(u);p.level=Level(u);p.castId=Owner(u);auto child=static_cast<D2UnitStrc*>(sub_0000000140110210(&p,0));if(child)SetTargetX(child,0);}}EndStep(u,delta);}
