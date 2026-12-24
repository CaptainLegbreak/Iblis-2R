#include "D2Assert.h"
extern "C" float __cdecl ceilf(float); // 0x0000000141518C38
static __forceinline float __cdecl Call_ceilf(float a0) { return ceilf(a0); }
#pragma function(ceilf)
struct MissileData{char a[0x10];short total;char a12[2];float frame;int previous;char a1C[0x14];int target;};
struct Motion{char a[0x1C];int x,y,z;};struct Gfx{char a[0x448];Motion*motion;};
struct D2UnitStrc{int type,cls,id,mode;MissileData*data;char a18[0x44];int frame,previous,total;short speed;char a6A[0xE];Gfx*gfx;char a80[0xA4];unsigned flags,flagsEx;char a12C[0x91];unsigned char version;};
struct Object140107760;
void MISSILE_CltDoCommon(Object140107760*,float); // 0x000000014010EBA0
inline void Common(D2UnitStrc*u,float f){MISSILE_CltDoCommon(reinterpret_cast<Object140107760*>(u),f);}
inline int UnitType(D2UnitStrc* u) { if (!u) return 6; return u->type; }
__forceinline int Current(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return int(Call_ceilf(d->frame/40.f));}
__forceinline int Remaining(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int left=Current(u);return d->total-left;}
inline void Previous(D2UnitStrc*u,int frame){if(u&&u->type==3&&u->data)u->data->previous=frame;}
// Complete CommonMissile getters227/237, actual modern float40 frame view independently matched11C990.
struct Setting_0000000140093760;
Setting_0000000140093760*sub_00000001400988D0(); // 0x00000001400988D0
struct sub_00000001407B2D20_Pipe;
void sub_00000001407B2D20(sub_00000001407B2D20_Pipe*); // 0x00000001407B2D20
inline int CameraEnabled(){using Query=int(*)(sub_00000001407B2D20_Pipe*);return reinterpret_cast<Query>(&sub_00000001407B2D20)(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_00000001400988D0()));}
struct Settings_077F30;
extern Settings_077F30*g_0000000141D22448; // 0x0000000141D22448
struct Clock{char a[8];unsigned tick;};
extern int g_0000000141DEB1AC; // 0x0000000141DEB1AC
extern int g_0000000141DEAD84; // 0x0000000141DEAD84
extern int g_0000000141DEAD80; // 0x0000000141DEAD80
extern unsigned g_0000000141DEAD8C; // 0x0000000141DEAD8C
extern int g_0000000141DEAD54; // 0x0000000141DEAD54
void sub_0000000140107BA0(D2UnitStrc* u, int target); // 0x0000000140107BA0
struct Unit;
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
inline int*TargetWord(D2UnitStrc*u,unsigned){ if(u&&u->type==3){auto d=u->data;if(!d)return nullptr;return &d->target;}return nullptr; }
inline int TargetX(D2UnitStrc*u){ auto p=TargetWord(u,0x30);if(!p)return 0;return *p; }
// Missile that circles its object: at ten frames left it calls the finishing effect and shakes the camera.
// 0x0000000140107E30
void MISSILE_CltDoObjectRing(D2UnitStrc* u, float delta)
{
    const int id = TargetX(u);
    const int left = Remaining(u);
    if (CLIENT_FindUnit(id, 2))
    {
        if (left == 10)
        {
            sub_0000000140107BA0(u, id);
            if (CameraEnabled())
            {
                g_0000000141DEB1AC = 0x50;
                g_0000000141DEAD84 = 0x50;
                g_0000000141DEAD80 = 0x190;
                g_0000000141DEAD8C = reinterpret_cast<Clock*>(g_0000000141D22448)->tick;
                g_0000000141DEAD54 = 4;
            }
        }
        Previous(u, Remaining(u));
    }
    Common(u, delta);
}
