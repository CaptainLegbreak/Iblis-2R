#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x00000001415A72F8
#pragma function(ceilf)
struct MissileData{char a[0x10];short total;char a12[2];float frame;int previous;};
struct Motion{char a[0x1C];int x,y,z;};struct Gfx{char a[0x448];Motion*motion;};
struct D2UnitStrc{unsigned type;int cls,id,mode;MissileData*data;char a18[0x44];int frame,previous,total;short speed;char a6A[0xE];Gfx*gfx;char a80[0xA4];unsigned flags,flagsEx;char a12C[0x91];unsigned char version;};
struct sub_000000014011C990_Obj;
void sub_00000001401300B0(sub_000000014011C990_Obj*,float); // 0x00000001401300B0
inline void Common(D2UnitStrc*u,float f){sub_00000001401300B0(reinterpret_cast<sub_000000014011C990_Obj*>(u),f);}
inline int Current(D2UnitStrc*u){if(u&&u->type==3&&u->data)return int(ceilf(u->data->frame/40.0f));return 0;}
inline int Remaining(D2UnitStrc*u){auto d=(u&&u->type==3)?u->data:nullptr;if(d)return d->total-int(ceilf(d->frame/40.0f));return 0;}
inline void Previous(D2UnitStrc*u,int frame){if(u&&u->type==3&&u->data)u->data->previous=frame;}
// Complete CommonMissile getters227/237, actual modern float40 frame view independently matched11C990.
struct Unit;struct Unit_14006EC60;struct Unit_140119820;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x000000014006EC60
struct Unit_0000000140130B20;
void sub_0000000140130B20(Unit_0000000140130B20*); // 0x0000000140130B20
bool sub_0000000140130EF0(Unit*,Unit*); // 0x0000000140130EF0
void sub_0000000140131390(Unit_140119820*); // 0x0000000140131390
void sub_000000014028DB20(void*,void*); // 0x000000014028DB20
struct Record_1400DD730{char a[0x1B4];unsigned char requireTarget;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
inline D2UnitStrc*Owner(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));}
inline unsigned Type(D2UnitStrc*u){return u?u->type:6u;}
inline int Dead(D2UnitStrc*u){if(u->flags&0x10000)return true;switch(Type(u)){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return u->flagsEx&0x4000000;}}
inline void Hit(D2UnitStrc*u){if(!u||!(u->flags&0x200000))return;auto row=sub_00000001400DD730(u->version,u->cls);Owner(u);if(row&&(!row->requireTarget||sub_0000000140130EF0(reinterpret_cast<Unit*>(u),nullptr)))sub_0000000140131390(reinterpret_cast<Unit_140119820*>(u));}
// Full source-known CltMissileHit(nullTarget,0) ordinary hit/remove specialization, APIs opaque.
inline void Frame(D2UnitStrc*u,float delta){u->previous=u->frame;u->frame+=int(static_cast<long long>(float(u->speed)*delta));if(u->frame+u->speed>=u->total)u->flagsEx|=0x8000000;else u->flagsEx&=~0x8000000u;if(u->frame>=u->total)u->frame%=u->total;}
// Complete ordinary Unit frame advancement; physical64 float-to-integer conversion retained before normal DWORD frame arithmetic.
// 0x000000014011F670
void MISSILE_CltDoOwnerStep(D2UnitStrc*u,float delta){auto owner=Owner(u);if(!owner){sub_0000000140130B20(reinterpret_cast<Unit_0000000140130B20*>(u));return;}if((Type(owner)==0||Type(owner)==1)&&Dead(owner)){Hit(u);return;}sub_000000014028DB20(u,owner);Frame(u,delta);}
