#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x0000000141518C38
#pragma function(ceilf)
struct MissileData{char a[0x10];short total;char a12[2];float frame;int previous;};
struct Motion{char a[0x1C];int x,y,z;};struct Gfx{char a[0x448];Motion*motion;};
struct D2UnitStrc{unsigned type;int cls,id,mode;MissileData*data;char a18[0x44];int frame,previous,total;short speed;char a6A[0xE];Gfx*gfx;char a80[0xA4];unsigned flags,flagsEx;char a12C[0x91];unsigned char version;};
struct sub_00000001400FBA10_Obj;
void sub_000000014010EBA0(sub_00000001400FBA10_Obj*,float); // 0x000000014010EBA0
inline void Common(D2UnitStrc*u,float f){sub_000000014010EBA0(reinterpret_cast<sub_00000001400FBA10_Obj*>(u),f);}
inline int Current(D2UnitStrc*u){if(u&&u->type==3&&u->data)return int(ceilf(u->data->frame/40.0f));return 0;}
inline int Remaining(D2UnitStrc*u){auto d=(u&&u->type==3)?u->data:nullptr;if(d)return d->total-int(ceilf(d->frame/40.0f));return 0;}
inline void Previous(D2UnitStrc*u,int frame){if(u&&u->type==3&&u->data)u->data->previous=frame;}
// Complete CommonMissile getters227/237, actual modern float40 frame view independently matched11C990.
struct Unit;struct Unit_140067500;struct Unit_1400F8830;
Unit*sub_0000000140067500(Unit_140067500*); // 0x0000000140067500
struct Unit_000000014010F610;
void sub_000000014010F610(Unit_000000014010F610*); // 0x000000014010F610
bool sub_000000014010FA00(Unit*,Unit*); // 0x000000014010FA00
void sub_000000014010FEA0(Unit_1400F8830*); // 0x000000014010FEA0
void sub_0000000140246AF0(void*,void*); // 0x0000000140246AF0
struct Record_1400C5F30{char a[0x1B4];unsigned char requireTarget;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
inline D2UnitStrc*Owner(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));}
inline unsigned Type(D2UnitStrc*u){return u?u->type:6u;}
inline int Dead(D2UnitStrc*u){if(u->flags&0x10000)return true;switch(Type(u)){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return u->flagsEx&0x4000000;}}
inline void Hit(D2UnitStrc*u){if(!u||!(u->flags&0x200000))return;auto row=sub_00000001400C5F30(u->version,u->cls);Owner(u);if(row&&(!row->requireTarget||sub_000000014010FA00(reinterpret_cast<Unit*>(u),nullptr)))sub_000000014010FEA0(reinterpret_cast<Unit_1400F8830*>(u));}
// Full source-known CltMissileHit(nullTarget,0) ordinary hit/remove specialization, APIs opaque.
inline void Frame(D2UnitStrc*u,float delta){u->previous=u->frame;u->frame+=int(static_cast<long long>(float(u->speed)*delta));if(u->frame+u->speed>=u->total)u->flagsEx|=0x8000000;else u->flagsEx&=~0x8000000u;if(u->frame>=u->total)u->frame%=u->total;}
// Complete ordinary Unit frame advancement; physical64 float-to-integer conversion retained before normal DWORD frame arithmetic.
// 0x00000001400FE7E0
void MISSILE_CltDoOwnerStep(D2UnitStrc*u,float delta){auto owner=Owner(u);if(!owner){sub_000000014010F610(reinterpret_cast<Unit_000000014010F610*>(u));return;}if((Type(owner)==0||Type(owner)==1)&&Dead(owner)){Hit(u);return;}sub_0000000140246AF0(u,owner);Frame(u,delta);}
