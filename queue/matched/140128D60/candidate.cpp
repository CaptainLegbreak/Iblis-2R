#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x00000001415A72F8
static __forceinline float __cdecl Call_ceilf(float a0) { return ceilf(a0); }
#pragma function(ceilf)
struct MissileData{char a[0x10];short total;char a12[2];float frame;int previous;char a1C[0x14];int target;};
struct Motion{char a[0x1C];int x,y,z;};struct Gfx{char a[0x448];Motion*motion;};
struct D2UnitStrc{int type,cls,id,mode;MissileData*data;char a18[0x44];int frame,previous,total;short speed;char a6A[0xE];Gfx*gfx;char a80[0xA4];unsigned flags,flagsEx;char a12C[0x91];unsigned char version;};
struct Object140128690;
void sub_00000001401300B0(Object140128690*,float); // 0x00000001401300B0
inline void Common(D2UnitStrc*u,float f){sub_00000001401300B0(reinterpret_cast<Object140128690*>(u),f);}
inline int UnitType(D2UnitStrc* u) { if (!u) return 6; return u->type; }
__forceinline int Current(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return int(Call_ceilf(d->frame/40.f));}
__forceinline int Remaining(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int left=Current(u);return d->total-left;}
inline void Previous(D2UnitStrc*u,int frame){if(u&&u->type==3&&u->data)u->data->previous=frame;}
// Complete CommonMissile getters227/237, actual modern float40 frame view independently matched11C990.
struct Setting_00000001400A4060;
Setting_00000001400A4060*sub_00000001400A94A0(); // 0x00000001400A94A0
struct sub_0000000140823E40_Pipe;
void sub_0000000140823E40(sub_0000000140823E40_Pipe*); // 0x0000000140823E40
inline int CameraEnabled(){using Query=int(*)(sub_0000000140823E40_Pipe*);return reinterpret_cast<Query>(&sub_0000000140823E40)(reinterpret_cast<sub_0000000140823E40_Pipe*>(sub_00000001400A94A0()));}
struct Settings_077F30;
extern Settings_077F30*g_0000000141E11688; // 0x0000000141E11688
struct Clock{char a[8];unsigned tick;};
extern int g_0000000141EDA44C; // 0x0000000141EDA44C
extern int g_0000000141EDA024; // 0x0000000141EDA024
extern int g_0000000141EDA020; // 0x0000000141EDA020
extern unsigned g_0000000141EDA02C; // 0x0000000141EDA02C
extern int g_0000000141ED9FF4; // 0x0000000141ED9FF4
void sub_0000000140128AD0(D2UnitStrc* u, int target); // 0x0000000140128AD0
struct Unit;
Unit* sub_000000014006DD30(int id, int type); // 0x000000014006DD30
inline int*TargetWord(D2UnitStrc*u,unsigned){ if(u&&u->type==3){auto d=u->data;if(!d)return nullptr;return &d->target;}return nullptr; }
inline int TargetX(D2UnitStrc*u){ auto p=TargetWord(u,0x30);if(!p)return 0;return *p; }
// Missile that circles its object: at ten frames left it calls the finishing effect and shakes the camera.
// 0x0000000140128D60
void MISSILE_CltDoObjectRing(D2UnitStrc* u, float delta)
{
    const int id = TargetX(u);
    const int left = Remaining(u);
    if (sub_000000014006DD30(id, 2))
    {
        if (left == 10)
        {
            sub_0000000140128AD0(u, id);
            if (CameraEnabled())
            {
                g_0000000141EDA44C = 0x50;
                g_0000000141EDA024 = 0x50;
                g_0000000141EDA020 = 0x190;
                g_0000000141EDA02C = reinterpret_cast<Clock*>(g_0000000141E11688)->tick;
                g_0000000141ED9FF4 = 4;
            }
        }
        Previous(u, Remaining(u));
    }
    Common(u, delta);
}
