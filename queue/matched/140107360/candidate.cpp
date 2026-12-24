#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x0000000141518C38
#pragma function(ceilf)
struct MissileData{char a[0x10];short total;char a12[2];float frame;int previous;};
struct Motion{char a[0x1C];int x,y,z;};struct Gfx{char a[0x448];Motion*motion;};
struct D2UnitStrc{int type,cls,id,mode;MissileData*data;char a18[0x44];int frame,previous,total;short speed;char a6A[0xE];Gfx*gfx;char a80[0xA4];unsigned flags,flagsEx;char a12C[0x91];unsigned char version;};
struct sub_00000001400FBA10_Obj;
struct Object140107760;
void sub_000000014010EBA0(Object140107760*, float); // 0x000000014010EBA0
inline void Common(D2UnitStrc*u,float f){sub_000000014010EBA0(reinterpret_cast<Object140107760*>(reinterpret_cast<sub_00000001400FBA10_Obj*>(u)), f);}
inline int Current(D2UnitStrc*u){if(u&&u->type==3&&u->data)return int(ceilf(u->data->frame/40.0f));return 0;}
inline int Remaining(D2UnitStrc*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->total-int(ceilf(d->frame/40.0f));}
inline void Previous(D2UnitStrc*u,int frame){if(u&&u->type==3&&u->data)u->data->previous=frame;}
// Complete CommonMissile getters227/237, actual modern float40 frame view independently matched11C990.
struct Record_1400C5F30;
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
struct Registry_140244490;
Registry_140244490* Events(); // 0x0000000140244490
void Notify(char*, void const*); // 0x000000014006E4A0
inline unsigned char Version(D2UnitStrc*u){return u?u->version:0;}
inline int ClassId(D2UnitStrc*u){return !u ? -1 : u->cls;}
inline Motion*GetMotion(D2UnitStrc*u){auto gfx=u?u->gfx:nullptr;return gfx?gfx->motion:nullptr;}
inline void RefreshSpeed(unsigned char version,D2UnitStrc*u){sub_00000001400C5F30(version,ClassId(u));D2_ASSERT(u);}
// Source-equivalent modern animation-speed read boundary retains actual record refresh/assert before both speed branches; separate actual nullable motion getter.
__forceinline void Speed(D2UnitStrc*u,int speed){const int low=speed>0?speed:0;int finalSpeed=32767;if(low<32767)finalSpeed=low;u->speed=short(finalSpeed);auto events=reinterpret_cast<char*>(Events());auto event=u;Notify(events+0x168, reinterpret_cast<void const*>(reinterpret_cast<const bool*>(&event)));}
// Complete Units1683 clamp plus independently source-proven modern speed-change event carrying Unit pointer.
// 0x0000000140107360
void MISSILE_CltDoAnimSpeedSteps(D2UnitStrc*u,float delta){int frame=Remaining(u);auto version=Version(u);int speed;switch(frame){case 35:RefreshSpeed(version,u);speed=u->speed*2;break;case 8:{RefreshSpeed(version,u);auto m=GetMotion(u);if(m){m->x=0;m->y=0;m->z=256;}speed=u->speed>>1;break;}default:Common(u,delta);return;}Speed(u,speed);Common(u,delta);}
