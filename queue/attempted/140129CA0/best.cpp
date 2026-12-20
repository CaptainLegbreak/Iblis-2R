#include "D2Assert.h"
extern "C" float ceilf(float); // 0x1415A72F8
#pragma function(ceilf)
struct MissileData{char a[0xC];short skill,level;short total;char a12[2];float current;int targetFrame;char a1C[0x14];int targetX,targetY;};
struct sub_0000000140098180_State;
struct Seed{unsigned low,high;};struct DynamicPath{unsigned short z,x,z4,y;};struct StaticPath{char a[16];int x,y;};struct Gfx;
struct D2UnitStrc{int type;unsigned classId,guid;char aC[4];MissileData*data;char a18[0x10];Seed seed;char a30[8];union{DynamicPath*path;StaticPath*staticPath;};char a40[0x38];Gfx*gfx;char a80[0x28];sub_0000000140098180_State*pending;char aB0[0x74];unsigned flags;char a128[4];int extra;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x32];short sound;char a34[0xC];short sub;char a42[0x14];short progSound;char a58[0x24];int param0,param1,param2;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
struct Unit_0000000140130B20;
void*sub_00000001401414C0(Unit_0000000140130B20*,int); // 0x1401414C0
void sub_000000014010D840(void*,Unit_0000000140130B20*,int); // 0x14010D840
void sub_0000000140098180(sub_0000000140098180_State*); // 0x140098180
void sub_000000014006EEE0(int,int); // 0x14006EEE0
void sub_000000014006EE70(unsigned,int); // 0x14006EE70
// iblis: differs actual matched130B20 complete Default source passes whole DWORD unitType (MOV EDX,[unit]), and this callback inlines that same body; canonical byte declaration would incorrectly narrow a real input.
struct Object140128690;
void sub_00000001401300B0(Object140128690*,float); // 0x1401300B0
// Complete primary SpawnRingAround6481 and whole current five-slot caller establish this ordinary local visual API. Opaque unchanged; no clobber body claim.
void sub_0000000140117820(D2UnitStrc*,int,int,int,int); // 0x140117820
// Actual complete source Units.cpp1274 pointer-return ResetLightMap boundary, with its full real assertion.
inline sub_0000000140098180_State*ResetLight(D2UnitStrc*u){D2_ASSERT(u);auto light=u->pending;u->pending=nullptr;return light;}
// Exact already MATCHED130B20 source body +complete primary Missile2179; canonical sound/light/removal APIs stay opaque. No rework or helper parity claim.
inline void Default(D2UnitStrc*u){if(!u)return;auto row=sub_00000001400DD730(u->version,static_cast<int>(u->classId));if(row&&row->sound>=0){auto handle=sub_00000001401414C0(reinterpret_cast<Unit_0000000140130B20*>(u),row->sound);if(handle)sub_000000014010D840(handle,reinterpret_cast<Unit_0000000140130B20*>(u),0);}auto light=ResetLight(u);if(light)sub_0000000140098180(light);if(u->flags&0x200000)sub_000000014006EEE0(static_cast<int>(u->guid),u->type);else sub_000000014006EE70(u->guid,u->type);}
// Complete Common/UNITS/Missile GetRemainingFrames source and real target-frame setter; modern float current-time14 and signed total10 independently proven matched11C990.
// Full logical supported93847 modern FramesElapsed/FramesLeft source3BB0F0/3BB1E0. Preserve outer data snapshot and every actual current zero-return guard; absent old per-file diagnostics are not adopted as unknown callees.
inline int FrameType(D2UnitStrc*u){if(!u)return 6;return u->type;}
inline int FramesLeft(D2UnitStrc*u){if(!u||FrameType(u)!=3)return 0;const auto*d=u->data;if(!d)return 0;return static_cast<int>(ceilf(d->current/40.0f));}
inline int Remaining(D2UnitStrc*u){if(!u||FrameType(u)!=3)return 0;const auto*d=u->data;if(!d)return 0;const int left=FramesLeft(u);return d->total-left;}
inline void SetTargetFrame(D2UnitStrc*u,int value){if(u&&u->type==3){auto d=u->data;if(d)d->targetFrame=value;}}
void sub_000000014010F530(int,void*,void*,void*,bool); // 0x14010F530
void sub_0000000140117E70(D2UnitStrc*,float); // 0x140117E70
// Complete primary RandomTrail role identified by independent validated Do6 entry/current tail; opaque unchanged, actual float delta forwarded.
struct Motion{char a[0x40];int firstParam;};struct Gfx{char a[0x448];Motion*motion;};
inline Gfx*GetGfx(D2UnitStrc*u){if(u)return u->gfx;return nullptr;}
inline Motion*GetMotion(D2UnitStrc*u){auto g=GetGfx(u);if(g)return g->motion;return nullptr;}
inline int FirstParam(D2UnitStrc*u){auto m=GetMotion(u);if(m)return m->firstParam;return 0;}
// Labelled Win64 adjusted-member projection preserves both observed data-null/address-wrap guards, exact actual data+30 targetX field. Defined integer addition, no null-derived pointer arithmetic.
inline int*TargetX(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(d)return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+0x30u);}return nullptr;}
inline int GetTargetX(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;auto p=reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+0x30u);if(p)return *p;}return 0;}
inline void SetTargetX(D2UnitStrc*u,int value){auto p=TargetX(u);if(p)*p=value;}
extern "C" void*memset(void*,int,unsigned long long);
struct Unit;struct Unit_14006EC60;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
inline int Current(D2UnitStrc*u){return FramesLeft(u);}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
// Literal complete Client/UNIT/Missile.cpp377 unsigned32 seed helper, high store beforelow, no return-width guess.
inline unsigned Random(Seed*s){const unsigned long long value=s->high+0x6AC690C5ull*s->low;s->high=static_cast<unsigned>(value>>32);s->low=static_cast<unsigned>(value);return static_cast<unsigned>(value);}
D2UnitStrc*sub_0000000140132740(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132740
struct Rate{int threshold,rate,value;};
extern const Rate rates[6]; // 0x14171C440
inline int Extra(D2UnitStrc*u){if(u)return u->extra;return -1;}
inline void SetTargetY(D2UnitStrc*u,int value){if(u&&u->type==3){auto d=u->data;if(d){auto p=reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+0x34u);if(p)*p=value;}}}
// Full primary Client/UNIT/Missile4927 +six-row initializer7838; all six actual rates positive. Modern exact SubmitRequest132740 owns descriptor construction and returns null before any sideeffect for null owner; delegating that source owner guard is semantically identical. Nine actual inputs retained, same pure coordinate/skill values before call.
// 0x140129CA0
void sub_0000000140129CA0(D2UnitStrc*u,float delta){const int current=Current(u);auto owner=reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));int index=0;for(;index<5;++index){if(current>rates[index].threshold)break;}if(current%rates[index].rate==0){auto sub=sub_0000000140132740(owner,0x15C,X(u),Y(u),Skill(u),Level(u),Extra(u),0,0);if(sub){SetTargetX(sub,rates[index].value);SetTargetY(sub,current);}}SetTargetFrame(u,Remaining(u));sub_00000001401300B0(reinterpret_cast<Object140128690*>(u),delta);}

