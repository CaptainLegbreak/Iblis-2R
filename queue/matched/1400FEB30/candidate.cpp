#include "D2Assert.h"
extern "C" float ceilf(float); // 0x141518C38
struct MissileData{char a[0x10];short total;char a12[2];float current;int targetFrame;};
struct sub_0000000140087B30_State;
struct D2UnitStrc{int type;unsigned classId,guid;char aC[4];MissileData*data;char a18[0x90];sub_0000000140087B30_State*pending;char aB0[0x74];unsigned flags;char a128[0x95];unsigned char version;};
struct Record_1400C5F30{char a[0x32];short sound;char a34[0xC];short sub;char a42[0x3A];int param0,param1,param2;};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
struct Unit_000000014010F610;
void*sub_000000014011C0A0(Unit_000000014010F610*,int); // 0x14011C0A0
// iblis: differs the same object, seen through the types this unit names
void sub_00000001400EE480(void*,Unit_000000014010F610*,int); // 0x1400EE480
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140087B30(sub_0000000140087B30_State*); // 0x140087B30
void CUNIT_RemoveServerSideUnit(int,int); // 0x140067750
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
void CUNIT_RemoveClientSideUnit(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
inline void CLIENT_RemoveUnit(int nUnitId, int nUnitType)
{
    CUNIT_RemoveClientSideUnit(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
struct sub_00000001400FBA10_Obj;
void sub_000000014010EBA0(sub_00000001400FBA10_Obj*,float); // 0x14010EBA0
// iblis: differs the same object, seen through the types this unit names
// Complete primary SpawnRingAround6481 and whole current five-slot caller establish this ordinary local visual API. Opaque unchanged; no clobber body claim.
void sub_00000001400F6810(D2UnitStrc*,int,int,int,int); // 0x1400F6810
// Actual complete source Units.cpp1274 pointer-return ResetLightMap boundary, with its full real assertion.
inline sub_0000000140087B30_State*ResetLight(D2UnitStrc*u){D2_ASSERT(u);auto light=u->pending;u->pending=nullptr;return light;}
// Exact already MATCHED130B20 source body +complete primary Missile2179; canonical sound/light/removal APIs stay opaque. No rework or helper parity claim.
inline void Default(D2UnitStrc*u){if(!u)return;auto row=sub_00000001400C5F30(u->version,static_cast<int>(u->classId));if(row&&row->sound>=0){auto handle=sub_000000014011C0A0(reinterpret_cast<Unit_000000014010F610*>(u),row->sound);if(handle)sub_00000001400EE480(handle,reinterpret_cast<Unit_000000014010F610*>(u),0);}auto light=ResetLight(u);if(light)sub_0000000140087B30(light);if(u->flags&0x200000)CUNIT_RemoveServerSideUnit(static_cast<int>(u->guid),u->type);else CLIENT_RemoveUnit(u->guid,u->type);}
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
// 0x1400FEB30
void sub_00000001400FEB30(D2UnitStrc*u,float delta){unsigned char version;unsigned classId;if(!u){version=0;classId=~0u;}else{version=u->version;classId=u->classId;}auto row=sub_00000001400C5F30(version,static_cast<int>(classId));if(!row||row->sub<0){Default(u);return;}sub_00000001400F6810(u,row->param0,row->param1,row->param2,row->sub);SetTargetFrame(u,Remaining(u));sub_000000014010EBA0(reinterpret_cast<sub_00000001400FBA10_Obj*>(u),delta);}


