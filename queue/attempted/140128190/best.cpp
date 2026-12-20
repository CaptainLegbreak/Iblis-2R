#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x00000001415A72F8
#pragma function(ceilf)
struct MissileData{char a[0x10];short total;char a12[2];float frame;int previous;};
struct Motion{char a[0x1C];int x,y,z;};struct Gfx{char a[0x448];Motion*motion;};
struct D2UnitStrc{int type,cls,id,mode;MissileData*data;char a18[0x44];int frame,previous,total;short speed;char a6A[0xE];Gfx*gfx;char a80[0xA4];unsigned flags,flagsEx;char a12C[0x91];unsigned char version;};
struct sub_000000014011C990_Obj;
void sub_00000001401300B0(sub_000000014011C990_Obj*,float); // 0x00000001401300B0
inline void Common(D2UnitStrc*u,float f){sub_00000001401300B0(reinterpret_cast<sub_000000014011C990_Obj*>(u),f);}
inline int Current(D2UnitStrc*u){if(u&&u->type==3&&u->data)return int(ceilf(u->data->frame/40.0f));return 0;}
inline int Remaining(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return int(d->total)-Current(u);}return 0;}
inline void Previous(D2UnitStrc*u,int frame){if(u&&u->type==3&&u->data)u->data->previous=frame;}
// Complete CommonMissile getters227/237, actual modern float40 frame view independently matched11C990.
struct Setting_00000001400A4060;
Setting_00000001400A4060*sub_00000001400A94A0(); // 0x00000001400A94A0
struct sub_0000000140823E40_Pipe;
void sub_0000000140823E40(sub_0000000140823E40_Pipe*); // 0x0000000140823E40
inline int CameraEnabled(){using Query=int(*)(sub_0000000140823E40_Pipe*);return reinterpret_cast<Query>(&sub_0000000140823E40)(reinterpret_cast<sub_0000000140823E40_Pipe*>(sub_00000001400A94A0()));}
// Labelled physical return view: existing matched823E40's final virtual Process returns int in EAX, consumed here; canonical legacyvoid declaration retained. Known Camera Shake option getter, no body reconstruction.
struct Clock{char a[8];unsigned tick;};extern Clock*g_0000000141E11688; // 0x0000000141E11688
extern int g_0000000141EDA44C; // 0x0000000141EDA44C
extern int g_0000000141EDA024; // 0x0000000141EDA024
extern int g_0000000141EDA020; // 0x0000000141EDA020
extern unsigned g_0000000141EDA02C; // 0x0000000141EDA02C
extern int g_0000000141ED9FF4; // 0x0000000141ED9FF4
void sub_000000014010F530(int,void*,void*,void*,bool); // 0x000000014010F530
// Complete primary Missile3495 +View349 local camera fade, modern setting gate/engine clock and frameprevious publication retained. All API bodies opaque.
// 0x0000000140128190
void MISSILE_CltDoTimedSound(D2UnitStrc*u,float delta){int frame=Current(u);if(frame==150){if(CameraEnabled()){g_0000000141EDA44C=0;g_0000000141EDA024=4000;g_0000000141EDA020=0;g_0000000141EDA02C=g_0000000141E11688->tick;g_0000000141ED9FF4=25;}}else if(frame==50){sub_000000014010F530(0x121E,nullptr,nullptr,nullptr,false);}Previous(u,Remaining(u));Common(u,delta);}
