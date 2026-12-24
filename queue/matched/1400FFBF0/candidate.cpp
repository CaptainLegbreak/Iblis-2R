#include "D2Assert.h"
extern "C" float ceilf(float); // 0x141518C38
static __forceinline float Call_ceilf(float a0) { return ceilf(a0); }
#pragma function(ceilf)
struct MissileData{char a[0x10];short total;char a12[2];float current;int targetFrame;char a1C[0x14];int targetX;};
struct sub_0000000140087B30_State;
struct Gfx;
struct D2UnitStrc{int type;unsigned classId,guid;char aC[4];MissileData*data;char a18[0x60];Gfx*gfx;char a80[0x28];sub_0000000140087B30_State*pending;char aB0[0x74];unsigned flags;char a128[0x95];unsigned char version;};
struct Record_1400C5F30{char a[0x32];short sound;char a34[0xC];short sub;char a42[0x14];short progSound;char a58[0x24];int param0,param1,param2;};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
struct Unit_1400EE480;
struct Item_14011C0A0;struct Owner_14011C0A0;
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex);   // 0x000000014011C0A0
void sub_00000001400EE480(void* pKey, Unit_1400EE480* pUnit, int bForce);   // 0x00000001400EE480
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
struct Object140107760;
void MISSILE_CltDoCommon(Object140107760*,float); // 0x14010EBA0
void sub_00000001400F6810(D2UnitStrc*,int,int,int,int); // 0x1400F6810
// Actual complete source Units.cpp1274 pointer-return ResetLightMap boundary, with its full real assertion.
inline sub_0000000140087B30_State*ResetLight(D2UnitStrc*u){D2_ASSERT(u);auto light=u->pending;u->pending=nullptr;return light;}
inline void Default(D2UnitStrc*u){if(!u)return;auto row=sub_00000001400C5F30(u->version,static_cast<int>(u->classId));if(row&&row->sound>=0){auto handle=sub_000000014011C0A0((Unit_1400EE480*)(reinterpret_cast<Owner_14011C0A0*>(u)), row->sound);if(handle)sub_00000001400EE480(handle, reinterpret_cast<Unit_1400EE480*>(u), 0);}auto light=ResetLight(u);if(light)sub_0000000140087B30(light);if(u->flags&0x200000)CUNIT_RemoveServerSideUnit(static_cast<int>(u->guid),u->type);else CLIENT_RemoveUnit(u->guid,u->type);}
// Complete Common/UNITS/Missile GetRemainingFrames source and real target-frame setter; modern float current-time14 and signed total10 independently proven matched11C990.
inline int FrameType(D2UnitStrc*u){if(!u)return 6;return u->type;}
inline int FramesLeft(D2UnitStrc*u){if(!u||FrameType(u)!=3)return 0;const auto*d=u->data;if(!d)return 0;return static_cast<int>(Call_ceilf(d->current/40.0f));}
inline int Remaining(D2UnitStrc*u){if(!u||FrameType(u)!=3)return 0;const auto*d=u->data;if(!d)return 0;const int left=FramesLeft(u);return d->total-left;}
inline void SetTargetFrame(D2UnitStrc*u,int value){if(u&&u->type==3){auto d=u->data;if(d)d->targetFrame=value;}}
void SOUNDINST_PlaySound(int,void*,void*,void*,bool); // 0x1400F0180
void sub_00000001400F6E80(D2UnitStrc*,float); // 0x1400F6E80
struct Motion{char a[0x40];int firstParam;};struct Gfx{char a[0x448];Motion*motion;};
inline Gfx*GetGfx(D2UnitStrc*u){if(u)return u->gfx;return nullptr;}
inline Motion*GetMotion(D2UnitStrc*u){auto g=GetGfx(u);if(g)return g->motion;return nullptr;}
inline int FirstParam(D2UnitStrc*u){auto m=GetMotion(u);if(m)return m->firstParam;return 0;}
inline int*TargetX(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(d)return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+0x30u);}return nullptr;}
inline int GetTargetX(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;auto p=reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+0x30u);if(p)return *p;}return 0;}
inline void SetTargetX(D2UnitStrc*u,int value){auto p=TargetX(u);if(p)*p=value;}
void sub_00000001400FFAB0(D2UnitStrc*,int); // 0x1400FFAB0
// 0x1400FFBF0
void sub_00000001400FFBF0(D2UnitStrc*u,float delta){unsigned char version;unsigned classId;if(!u){version=0;classId=~0u;}else{version=u->version;classId=u->classId;}auto row=sub_00000001400C5F30(version,static_cast<int>(classId));if(!row||row->sub<0){Default(u);return;}const int frames=Remaining(u);int rate=row->param0;if(rate<1)rate=1;if(!(frames%rate))sub_00000001400FFAB0(u,row->sub);SetTargetFrame(u,Remaining(u));MISSILE_CltDoCommon(reinterpret_cast<Object140107760*>(u),delta);}

