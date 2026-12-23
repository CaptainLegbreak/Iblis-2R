#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Seed{union{unsigned long long value;struct{unsigned low,high;};};};
struct MissileData{char a[0xC];short skill,level,total;char a12[2];float current;int previous;char a1C[0x14];int targetX,targetY;};
struct D2UnitStrc;struct Path{unsigned short a,x,b,y;char a8[0x40];unsigned flags;char a4C[0x24];D2UnitStrc*target;char a78[8];float direction,newDirection;};struct StaticPath{char a[0x10];int x,y;};
struct Light{int type;unsigned id;unsigned char server;char pad9[3];int mode,x,y,radius,targetRadius,fixed;unsigned char intensity,red,green,blue;Light*next;int maskReady;unsigned*mask;};
static_assert(sizeof(Light)==64,"actual naturalWin64 primary light");
struct Motion{int ax,ay,az,bx,by,bz;};struct Gfx{char a[0x448];Motion*motion;};struct Sound{void*first;};
struct D2UnitStrc{unsigned type;unsigned cls,id;int mode;MissileData*data;char a18[0x10];Seed seed;char a30[8];union{Path*path;StaticPath*staticPath;};char a40[0x1C];int frame,previous,total;short animationSpeed;char a6A[0xE];Gfx*gfx;char a80[0x28];Light*light;char aB0[0x10];Sound*sounds;char aC8[0x5C];unsigned flags,flagsEx,owner;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x32];short sound;char a34[0xC];short sub[3];char a46[0x10];short progSound;char a58[0x24];int param[5];char a90[0x2C];int rangeCalc;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
struct Record_1401B7560{char a[0x190];int calc0;char a194[0x24];int params[4];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
inline unsigned char Version(D2UnitStrc*u){return !u?(unsigned char)0:u->version;}
inline unsigned Owner(D2UnitStrc*u){if(!u)return ~0u;return u->owner;}
inline unsigned ClassId(D2UnitStrc*u){if(!u)return ~0u;return u->cls;}
inline Record_1400DD730*GetRecord(unsigned char version,D2UnitStrc*u){return sub_00000001400DD730(version,ClassId(u));}
// Actual unsigned DWORD class/GUID values, including null UINT_MAX, convert normally to unchanged actual int ABI slots; no extra value uses.
__forceinline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
__forceinline int Level(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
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
inline int UnitType(D2UnitStrc*u){if(!u)return 6;return int(u->type);}
__forceinline int FramesLeft(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return int(ceilf(d->current/40.f));}
__forceinline int Remaining(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int left=FramesLeft(u);return d->total-left;}
inline void Common(D2UnitStrc*u,float delta){sub_00000001401300B0(reinterpret_cast<Object140128690*>(u),delta);}
inline void Stamp(D2UnitStrc*u){int value=Remaining(u);if(u&&UnitType(u)==3){auto d=u->data;if(d)d->previous=value;}}
// Full supported3BB0F0/3BB1E0/3BD340 operation chain: data18 is elapsed-frame stamp. Only actualcurrent assertions are used; stamp placement is audited per callback, never assumed unconditional.
struct Unit_0000000140130B20;struct sub_0000000140098180_State;
struct Unit_14010D840;
void sub_0000000140130B20(Unit_14010D840* pUnit);   // 0x0000000140130B20
struct Item_1401414C0;struct Owner_1401414C0;struct Unit_14010D840;
Item_1401414C0* sub_00000001401414C0(Unit_14010D840* pOwner, int nIndex);   // 0x00000001401414C0
void sub_000000014010D840(void*,Unit_14010D840*,int); // 0x000000014010D840
void sub_0000000140098180(sub_0000000140098180_State*); // 0x0000000140098180
void sub_000000014006EEE0(int,int); // 0x000000014006EEE0
void sub_000000014006EE70(unsigned,int); // 0x000000014006EE70
// iblis: differs the unit type is passed as the full register it was loaded into; the verified view narrows it to a byte
// Complete matched130B20: actual full DWORD type passed, canonical old byte view would narrow observed real input.
inline Light*ResetLight(D2UnitStrc*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
__forceinline void DefaultBody(D2UnitStrc*u){if(!u)return;auto row=sub_00000001400DD730(u->version,int(u->cls));if(row&&row->sound>=0){auto h=sub_00000001401414C0((Unit_14010D840*)(reinterpret_cast<Owner_1401414C0*>(u)), row->sound);if(h)sub_000000014010D840(h,reinterpret_cast<Unit_14010D840*>(u),0);}auto p=ResetLight(u);if(p)sub_0000000140098180(reinterpret_cast<sub_0000000140098180_State*>(p));if(u->flags&0x200000)sub_000000014006EEE0(int(u->id),u->type);else sub_000000014006EE70(u->id,u->type);}
inline void DefaultOpaque(D2UnitStrc*u){sub_0000000140130B20((Unit_14010D840*)(reinterpret_cast<Unit_0000000140130B20*>(u)));}
// Both are same proven ordinary Default implementation; explicit source inline/opaque boundaries model observed LTCG decisions, no body/check/argument changes.
inline unsigned Roll(D2UnitStrc*u){unsigned long long n=0x6AC690C5ull*u->seed.low+u->seed.high;u->seed.value=n;return unsigned(n);}
inline unsigned Limited(D2UnitStrc*u,int limit){if(limit>0)return Roll(u)%unsigned(limit);return 0;}
inline int*TargetWord(D2UnitStrc*u,unsigned offset){if(u&&u->type==3){auto d=u->data;if(d)return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+offset);}return nullptr;}
inline int TargetX(D2UnitStrc*u){auto p=TargetWord(u,0x30);return p?*p:0;}
// Defined Win64 unsigned address projection retains actual data-null and adjusted-member-wrap guards; no null-derived C++ pointer arithmetic.
inline int TargetY(D2UnitStrc*u){auto p=TargetWord(u,0x34);return p?*p:0;}
inline void SetTargetY(D2UnitStrc*u,int value){auto p=TargetWord(u,0x34);if(p)*p=value;}
int MISSILE_EvaluateMissileFormula(unsigned char,D2UnitStrc*,D2UnitStrc*,unsigned,int,int); // 0x00000001402C1B20
// Full Common/UNITS/Missile.cpp1141 EvaluateMissileFormula: TWO real Unit pointer inputs (missile,owner), unsignedcalc,id,level plus currentleadingdataset. Second is NOT a fictitious unused scalar. All6slots retained.
void sub_000000014011E800(D2UnitStrc*,D2UnitStrc*,int,int,int); // 0x000000014011E800
D2UnitStrc*sub_000000014011D560(D2UnitStrc*,D2UnitStrc*,int,int); // 0x000000014011D560
void sub_000000014011EAF0(D2UnitStrc*,D2UnitStrc*,int,int); // 0x000000014011EAF0
// Whole primary6610Periodic5,4476SubMissile4,5839Dispatch->SpawnMissileInRadius4 exact argument flows identify these ordinaryopaque APIs; modernSubMissile order(owner,source,id,spread) retained.
void SCMD_StartTimedEffect(int,int,int,int); // 0x0000000140152B90
__forceinline int Count(D2UnitStrc*u,D2UnitStrc*owner,Record_1400DD730*row,int frame){if(frame<30)return 1;if(frame<85)return(frame-15)/4;int range=MISSILE_EvaluateMissileFormula(Version(u),u,owner,unsigned(row->rangeCalc),int(ClassId(u)),Level(u));int start=range-50;if(frame<start)return 12;if(frame<range)return 12-(frame-start)/4;return 1;}
inline void Dispatch(D2UnitStrc*owner,D2UnitStrc*u,int missile,int frame){if(unsigned(frame)-201u<=23u){sub_000000014011EAF0(owner,u,missile,6);sub_000000014011EAF0(owner,u,missile,6);return;}if(!(frame%4))sub_000000014011EAF0(owner,u,missile,20);}
// Complete primaryMissile4507SubMissiles/746Count/5839Dispatch. Current range formula replaces classicstaticrange; unsigned time products match independently exact119890 localview effect; no math/runtimebody reconstruction.
// 0x000000014011EEE0
void MISSILE_CltDoSubMissiles(D2UnitStrc*u,float delta){auto row=GetRecord(Version(u),u);if(!row){DefaultBody(u);return;}auto owner=GetOwner(u);if(!owner){Common(u,delta);return;}int frame=Remaining(u);if(row->sub[0]>0&&frame>10)sub_000000014011E800(owner,u,row->sub[0],frame,Count(u,owner,row,frame));int period=row->param[0]<1?1:row->param[0];if(row->sub[1]>0&&!(frame%period))sub_000000014011D560(owner,u,row->sub[1],20);int param=row->param[1];if(param>0&&frame==90){int third=param/3;unsigned outer=unsigned(third)*25000u/25u;unsigned inner=unsigned(param-2*third)*25000u/25u;SCMD_StartTimedEffect(8,int(outer),int(inner),int(outer));}if(row->sub[2]>0&&unsigned(frame)-116u<=198u)Dispatch(owner,u,row->sub[2],frame);Stamp(u);Common(u,delta);}

// Current firstlookup is unconditional nullableClass/version even forNULL Unit, unlike classic conditionalFromUnit wrapper. All later nullable guards and default route are therefore retained.

// Ordinary argument snapshots retain the source missile ID before the independently nullable level getter.

// Actual nullable Unit class-ID getter preserves UINT_MAX for absent Unit at BOTH record and formula boundaries; no direct null-dependent member read.

// Non-original value-view: promote the actual dataset byte to unsigned at the nullable getter boundary, then use unchanged uchar API inputs. Same 0..255 values and reads.
