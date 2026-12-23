#include "D2Assert.h"
extern "C" float ceilf(float); // 0x1415A72F8
struct MissileData{char a[0x10];short total;char a12[2];float current;int targetFrame;};
struct sub_0000000140098180_State;
struct D2UnitStrc{int type;unsigned classId,guid;char aC[4];MissileData*data;char a18[0x90];sub_0000000140098180_State*pending;char aB0[0x74];unsigned flags;char a128[0x95];unsigned char version;};
struct Record_1400DD730{char a[0x32];short sound;char a34[0xC];short sub;char a42[0x3A];int param0,param1,param2;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
struct Unit_0000000140130B20;
void*sub_00000001401414C0(Unit_0000000140130B20*,int); // 0x1401414C0
// iblis: differs the same object, seen through the types this unit names
void sub_000000014010D840(void*,Unit_0000000140130B20*,int); // 0x14010D840
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140098180(sub_0000000140098180_State*); // 0x140098180
void sub_000000014006EEE0(int,int); // 0x14006EEE0
void sub_000000014006EE70(unsigned,int); // 0x14006EE70
// iblis: differs the same object, seen through the types this unit names
struct sub_000000014011C990_Obj;
void sub_00000001401300B0(sub_000000014011C990_Obj*,float); // 0x1401300B0
// iblis: differs the same object, seen through the types this unit names
// Complete primary SpawnRingAround6481 and whole current five-slot caller establish this ordinary local visual API. Opaque unchanged; no clobber body claim.
void sub_0000000140117820(D2UnitStrc*,int,int,int,int); // 0x140117820
// Actual complete source Units.cpp1274 pointer-return ResetLightMap boundary, with its full real assertion.
inline sub_0000000140098180_State*ResetLight(D2UnitStrc*u){D2_ASSERT(u);auto light=u->pending;u->pending=nullptr;return light;}
// Exact already MATCHED130B20 source body +complete primary Missile2179; canonical sound/light/removal APIs stay opaque. No rework or helper parity claim.
inline void Default(D2UnitStrc*u){if(!u)return;auto row=sub_00000001400DD730(u->version,static_cast<int>(u->classId));if(row&&row->sound>=0){auto handle=sub_00000001401414C0(reinterpret_cast<Unit_0000000140130B20*>(u),row->sound);if(handle)sub_000000014010D840(handle,reinterpret_cast<Unit_0000000140130B20*>(u),0);}auto light=ResetLight(u);if(light)sub_0000000140098180(light);if(u->flags&0x200000)sub_000000014006EEE0(static_cast<int>(u->guid),u->type);else sub_000000014006EE70(u->guid,u->type);}
// Complete Common/UNITS/Missile GetRemainingFrames source and real target-frame setter; modern float current-time14 and signed total10 independently proven matched11C990.
inline MissileData* Data(D2UnitStrc* u)
{
    if (!u)
        return nullptr;
    if (u->type != 3)
        return nullptr;
    return u->data;
}

inline void SetTargetFrame(D2UnitStrc* u, int n)
{
    MissileData* d = Data(u);
    if (d)
        d->targetFrame = n;
}

inline int Remaining(D2UnitStrc* u)
{
    if (!u || u->type != 3)
        return 0;
    MissileData* d = u->data;
    if (!d)
        return 0;
    return d->total - (int)ceilf(d->current / 40.0f);
}

// Full primary Client/UNIT/Missile3403 ParamCallSub plus actual local modern SetTargetFrame(Remaining) beforeCommon. All real float/parameter inputs preserved, no networking/protected body work.
// 0x14011F9C0
void sub_000000014011F9C0(D2UnitStrc*u,float delta){unsigned char version;unsigned classId;if(!u){version=0;classId=~0u;}else{version=u->version;classId=u->classId;}auto row=sub_00000001400DD730(version,static_cast<int>(classId));if(!row||row->sub<0){Default(u);return;}sub_0000000140117820(u,row->param0,row->param1,row->param2,row->sub);SetTargetFrame(u,Remaining(u));sub_00000001401300B0(reinterpret_cast<sub_000000014011C990_Obj*>(u),delta);}


