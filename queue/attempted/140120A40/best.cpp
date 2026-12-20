#include "D2Assert.h"
extern "C" float ceilf(float); // 0x1415A72F8
#pragma function(ceilf)
struct MissileData{char a[0x10];short total;char a12[2];float current;int targetFrame;char a1C[0x14];int targetX;};
struct sub_0000000140098180_State;
struct Gfx;
struct D2UnitStrc{int type;unsigned classId,guid;char aC[4];MissileData*data;char a18[0x60];Gfx*gfx;char a80[0x28];sub_0000000140098180_State*pending;char aB0[0x74];unsigned flags;char a128[0x95];unsigned char version;};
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
// Full supported93847 GetFramesElapsed3BB0F0/FramesLeft3BB1E0 logical source chain. Actual current caller has no per-file diagnostic sites; retain every current zero-return guard and exact ceil API. Captured outer data is read AFTER inner FramesLeft.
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
void sub_0000000140120900(D2UnitStrc*,int); // 0x140120900
// Full primary SubmitWithDirection1213 and independently matched1271D0 prove exact ordinary two-slot API; opaque unchanged.
// Complete primary Client/UNIT/Missile3470 PeriodicSub +actual modern elapsed update and floatdelta. FullDefault source stays intact.
// 0x140120A40
void sub_0000000140120A40(D2UnitStrc*u,float delta){unsigned char version;unsigned classId;if(!u){version=0;classId=~0u;}else{version=u->version;classId=u->classId;}auto row=sub_00000001400DD730(version,static_cast<int>(classId));if(!row||row->sub<0){Default(u);return;}const int frames=Remaining(u);int rate=row->param0;if(rate<1)rate=1;if(!(frames%rate))sub_0000000140120900(u,row->sub);SetTargetFrame(u,Remaining(u));sub_00000001401300B0(reinterpret_cast<Object140128690*>(u),delta);}

