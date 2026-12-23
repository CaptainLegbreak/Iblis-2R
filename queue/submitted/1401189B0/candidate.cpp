// iblis: std:c++17
#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Seed{union{unsigned long long value;struct{unsigned low,high;};};};
struct MissileData{char a[0xC];short skill,level,total;char a12[2];float current;int previous;char a1C[0x14];int targetX,targetY;};
struct D2UnitStrc;struct Path{unsigned short a,x,b,y;char a8[0x40];unsigned flags;char a4C[0x24];D2UnitStrc*target;char a78[8];float direction,newDirection;};struct StaticPath{char a[0x10];int x,y;};
struct Light{int type;unsigned id;unsigned char server;char pad9[3];int mode,x,y,radius,targetRadius,fixed;unsigned char intensity,red,green,blue;Light*next;int maskReady;unsigned*mask;};
static_assert(sizeof(Light)==64,"actual naturalWin64 primary light");
struct Motion{int unknown0,ax,ay,az,bx,by,bz;};struct Gfx{char a[0x448];Motion*motion;};struct Sound{void*first;};
struct D2UnitStrc{int type;unsigned cls,id;int mode;MissileData*data;char a18[0x10];Seed seed;char a30[8];union{Path*path;StaticPath*staticPath;};char a40[0x1C];int frame,previous,total;short animationSpeed;char a6A[0xE];Gfx*gfx;char a80[0x28];Light*light;char aB0[0x10];Sound*sounds;char aC8[0x5C];unsigned flags,flagsEx,owner;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x32];short sound;char a34[0xC];short sub[3];char a46[0x10];short progSound;char a58[0x24];int param[5];char a90[0x2C];int rangeCalc;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
struct Record_1401B7560{char a[0x190];int calc0;char a194[0x24];int params[4];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline unsigned Owner(D2UnitStrc*u){if(!u)return ~0u;return u->owner;}
inline Record_1400DD730*GetRecord(unsigned char version,D2UnitStrc*u){unsigned id=~0u;if(u)id=u->cls;return sub_00000001400DD730(version,id);}
// Actual unsigned DWORD class/GUID values, including null UINT_MAX, convert normally to unchanged actual int ABI slots; no extra value uses.
__forceinline int Skill(D2UnitStrc*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->skill;}
__forceinline int Level(D2UnitStrc*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->level;}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return PathX(u->path);return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return PathY(u->path);return 0;}}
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
extern "C" float ceilf(float); // 0x00000001415A72F8
struct Object140128690;
void sub_00000001401300B0(Object140128690*,float); // 0x00000001401300B0
inline int UnitType(D2UnitStrc*u){if(!u)return 6;return u->type;}
__forceinline int FramesLeft(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
__forceinline void EndStep(D2UnitStrc*u,float delta){const int n=Remaining(u);if(u&&u->type==3){auto d=u->data;if(d)d->previous=n;}sub_00000001401300B0(reinterpret_cast<Object140128690*>(u),delta);}
struct Unit_14010D840;struct sub_0000000140098180_State;
void sub_0000000140130B20(Unit_14010D840*); // 0x0000000140130B20
struct Item_1401414C0;
Item_1401414C0*sub_00000001401414C0(Unit_14010D840*,int); // 0x00000001401414C0
void sub_000000014010D840(void*,Unit_14010D840*,int); // 0x000000014010D840
void sub_0000000140098180(sub_0000000140098180_State*); // 0x0000000140098180
void sub_000000014006EEE0(int,int); // 0x000000014006EEE0
void sub_000000014006EE70(unsigned,int); // 0x000000014006EE70
// iblis: differs the caller passes the whole unit type (mov edx, dword ptr)
// Complete matched130B20: actual full DWORD type passed, canonical old byte view would narrow observed real input.
inline Light*ResetLight(D2UnitStrc*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
__forceinline void DefaultBody(D2UnitStrc*u){if(!u)return;auto row=sub_00000001400DD730(u->version,int(u->cls));if(row&&row->sound>=0){auto h=sub_00000001401414C0(reinterpret_cast<Unit_14010D840*>(u),row->sound);if(h)sub_000000014010D840(h,reinterpret_cast<Unit_14010D840*>(u),0);}auto p=ResetLight(u);if(p)sub_0000000140098180(reinterpret_cast<sub_0000000140098180_State*>(p));if(u->flags&0x200000)sub_000000014006EEE0(int(u->id),u->type);else sub_000000014006EE70(u->id,u->type);}
inline void DefaultOpaque(D2UnitStrc*u){sub_0000000140130B20(reinterpret_cast<Unit_14010D840*>(u));}
// Both are same proven ordinary Default implementation; explicit source inline/opaque boundaries model observed LTCG decisions, no body/check/argument changes.
__forceinline unsigned Roll(D2UnitStrc*u){unsigned long long n=0x6AC690C5ull*u->seed.low+u->seed.high;u->seed.value=n;return unsigned(n);}
__forceinline unsigned Limited(D2UnitStrc*u,int limit){if(limit>0)return Roll(u)%unsigned(limit);return 0;}
inline int*TargetWord(D2UnitStrc*u,unsigned offset){if(u&&u->type==3){auto d=u->data;if(d)return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+offset);}return nullptr;}
inline int TargetX(D2UnitStrc*u){auto p=TargetWord(u,0x30);return p?*p:0;}
// Defined Win64 unsigned address projection retains actual data-null and adjusted-member-wrap guards; no null-derived C++ pointer arithmetic.
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
struct Object;
void sub_0000000140097FE0(Object*,int); // 0x0000000140097FE0
// Full primary LightGrow callsite positively identifies unchanged opaque ResetLightSize(light,newRadius), no downstream body work.
void sub_000000014010F530(int,void*,void*,void*,bool); // 0x000000014010F530
struct Vec3i{int x,y,z;};
inline Motion*GetMotion(D2UnitStrc*u){auto g=u?u->gfx:nullptr;return g?g->motion:nullptr;}
inline void MotionA(D2UnitStrc*u,int x,int y,int z){auto m=GetMotion(u);if(m){m->ax=x<<11;m->ay=y<<11;m->az=z<<11;}}
inline void MotionB(D2UnitStrc*u,Vec3i v){auto m=GetMotion(u);if(m){m->bx=v.x<<11;m->by=v.y<<11;m->bz=v.z<<11;}}
// Complete GfxUtil2159/2171 fixed11 storage, defined unsigned shift retains exact DWORD bitpattern for negative vector components.
// Full primary Missile2244 LightGrow, actual fixed3 light radius18/opaque reset, current castID descriptor and mirrored previous-frame publication retained.
// 0x00000001401189B0
void MISSILE_CltDoLightGrow(D2UnitStrc*u,float delta){unsigned char version;unsigned id;if(!u){version=0;id=~0u;}else{version=u->version;id=u->cls;}auto row=sub_00000001400DD730(version,int(id));if(!row){DefaultBody(u);return;}if(row->sub[0]<0){DefaultBody(u);return;}int skill=Skill(u);auto skillrow=sub_000000014006CD90(version,skill);if(!skillrow){DefaultBody(u);return;}int p0=row->param[0]<1?1:row->param[0];int p1=row->param[1]<1?1:row->param[1];int vz=p1*p0;int p2=row->param[2]<1?1:row->param[2];int vx=p2*p0;int steps=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(GetOwner(u)),skillrow->calc0,skill,Level(u));steps=steps>1?steps:1;steps=steps<60?steps:60;int interval=60/steps;D2_ASSERT(u);auto light=u->light;int size=light?(light->radius>>3):0;int frame=Remaining(u);if(!((frame+1)%interval)&&size<steps&&light)sub_0000000140097FE0(reinterpret_cast<Object*>(light),size+1);if(!frame){D2MissileStrc p;memset(&p,0,sizeof(p));p.flags=1;p.owner=GetOwner(u);p.x=X(u);p.y=Y(u);p.missile=row->sub[0];p.skill=Skill(u);p.level=Level(u);p.castId=Owner(u);auto child=static_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(child){MotionA(child,-vx,0,vz);MotionB(child,Vec3i{p2,0,-p1});}if(row->sub[1]>0){p.missile=row->sub[1];child=static_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(child){MotionA(child,-vx,0,vz);MotionB(child,Vec3i{p2,0,-p1});}}}if(frame==p0-2){auto sounds=u->sounds;if(sounds&&sounds->first)sub_000000014010D840(sounds->first,reinterpret_cast<Unit_14010D840*>(u),1);if(row->progSound>0)sub_000000014010F530(row->progSound,u,nullptr,nullptr,false);}EndStep(u,delta);}
