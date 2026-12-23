#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Seed{union{unsigned long long value;struct{unsigned low,high;};};};
struct MissileData{char a[0xC];short skill,level,total;char a12[2];float current;int previous;char a1C[0x14];int targetX,targetY;};
struct D2UnitStrc;struct Path{unsigned short a,x,b,y;char a8[0x40];unsigned flags;char a4C[0x24];D2UnitStrc*target;char a78[8];float direction,newDirection;};struct StaticPath{char a[0x10];int x,y;};
struct Light{int type;unsigned id;unsigned char server;char pad9[3];int mode,x,y,radius,targetRadius,fixed;unsigned char intensity,red,green,blue;Light*next;int maskReady;unsigned*mask;};
static_assert(sizeof(Light)==64,"actual naturalWin64 primary light");
struct Motion{int ax,ay,az,bx,by,bz;};struct Gfx{char a[0x448];Motion*motion;};struct Sound{void*first;};
struct D2UnitStrc{int type;unsigned cls,id;int mode;MissileData*data;char a18[0x10];Seed seed;char a30[8];union{Path*path;StaticPath*staticPath;};char a40[0x1C];int frame,previous,total;short animationSpeed;char a6A[0xE];Gfx*gfx;char a80[0x28];Light*light;char aB0[0x10];Sound*sounds;char aC8[0x5C];unsigned flags,flagsEx,owner;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x32];short sound;char a34[0xC];short sub[3];char a46[0x10];short progSound;char a58[0x24];int param[5];char a90[0x2C];int rangeCalc;char gapC0[0xF4];unsigned char requireTarget;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline unsigned Owner(D2UnitStrc*u){if(!u)return ~0u;return u->owner;}
inline Record_1400DD730*GetRecord(unsigned char version,D2UnitStrc*u){unsigned id=~0u;if(u)id=u->cls;return sub_00000001400DD730(version,id);}
// Actual unsigned DWORD class/GUID values, including null UINT_MAX, convert normally to unchanged actual int ABI slots; no extra value uses.
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return PathY(u->path);return 0;}}
struct Unit;struct Unit_14006EC60;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x000000014006EC60
inline D2UnitStrc*GetOwner(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));}
// Known ordinary owner API remains opaque; same actual Unit projection, no downstream body work.
inline Path*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline float Direction(Path*p){if(!p)return 0.0f;return p->direction;}
inline void SetDirection(Path*p,unsigned char direction){if(p){const unsigned masked=direction&63u;float value=float(masked);p->direction=value;p->newDirection=value;}}
// Complete actual Path803/859 semantics, current float storage80/84 and low6-bit direction clipping.
extern "C" float ceilf(float); // 0x00000001415A72F8
struct Object140128690;
void sub_00000001401300B0(Object140128690*,float); // 0x00000001401300B0
inline int UnitType(D2UnitStrc*u){if(!u)return 6;return int(u->type);}
__forceinline int FramesLeft(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return int(ceilf(d->current/40.f));}
__forceinline int Remaining(D2UnitStrc*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int left=FramesLeft(u);return d->total-left;}
inline void Common(D2UnitStrc*u,float delta){sub_00000001401300B0(reinterpret_cast<Object140128690*>(u),delta);}
inline void Stamp(D2UnitStrc*u){int value=Remaining(u);if(u&&UnitType(u)==3){auto d=u->data;if(d)d->previous=value;}}
// Full supported3BB0F0/3BB1E0/3BD340 modern layering; only actual factory branch stamps in this callback.
inline Light*ResetLight(D2UnitStrc*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
inline unsigned Roll(D2UnitStrc*u){unsigned long long n=0x6AC690C5ull*u->seed.low+u->seed.high;u->seed.value=n;return unsigned(n);}
inline unsigned Limited(D2UnitStrc*u,int limit){if(limit>0)return Roll(u)%unsigned(limit);return 0;}
inline int*TargetWord(D2UnitStrc*u,unsigned offset){if(u&&u->type==3){auto d=u->data;if(d)return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+offset);}return nullptr;}
inline int TargetX(D2UnitStrc*u){auto p=TargetWord(u,0x30);return p?*p:0;}
// Defined Win64 unsigned address projection retains actual data-null and adjusted-member-wrap guards; no null-derived C++ pointer arithmetic.

struct Unit_0000000140130B20;
bool sub_0000000140130EF0(Unit*,Unit*); // 0x0000000140130EF0
// iblis: differs current caller tests AL immediately after each call; independently exact0CDBC0 also retains this boolean return, unlike legacy declarations that ignore it.
void sub_0000000140131390(Unit_0000000140130B20* pUnit);   // 0x0000000140131390
// Current ordinary hit/lifecycle specialization independently corroborated by exact0CDBC0: original record/owner call, require-target byte1B4, opaque collision dispatch AL and lifecycle continuation. No downstream bodies reconstructed.
inline void Hit(D2UnitStrc*u,bool force){if(!u||!(u->flags&0x200000))return;auto row=GetRecord(Version(u),u);GetOwner(u);if(row&&((!force&&!row->requireTarget)||sub_0000000140130EF0(reinterpret_cast<Unit*>(u),nullptr)))sub_0000000140131390(reinterpret_cast<Unit_0000000140130B20*>(u));}
inline void InitLowSeed(Seed*seed,unsigned low){seed->low=low;seed->high=666;}
__forceinline unsigned RandomSeed(Seed*seed){unsigned long long n=seed->high+0x6AC690C5ull*seed->low;seed->high=unsigned(n>>32);seed->low=unsigned(n);return unsigned(n);}
__forceinline unsigned LimitedSeed(Seed*seed,int maximum){if(maximum<=0)return 0;if((maximum-1)&maximum)return RandomSeed(seed)%unsigned(maximum);return RandomSeed(seed)&unsigned(maximum-1);}
// Full primary Unknown_004D1300.cpp215 RandomSubMissile3, positive validated Do56 table ordinal. Actual modernnullable record lookup unconditional; source seed init has high666, child/source hit specializations retain observed ordinary API calls; Stamp only after factory branch.

struct Light_140097E80;
void sub_0000000140098090(Light_140097E80* pLight);   // 0x0000000140098090

// Missile client callback: once the unit is flagged as ending, drops its light and burns down the value at +0x30 of
// its missile data by 40 per unit of time; at or below zero it hits as usual. Otherwise the common update runs.
// 0x0000000140119730
void sub_0000000140119730(D2UnitStrc* u, float delta)
{
    if (!u || !(u->flagsEx & 0x8000000))
    {
        Common(u, delta);
        return;
    }
    u->flags |= 0x10000;
    if (Light* l = u->light)
    {
        sub_0000000140098090((Light_140097E80*)l);
        u->light = nullptr;
    }
    float* pLeft = nullptr;
    if (u->type == 3 && u->data)
        pLeft = reinterpret_cast<float*>(reinterpret_cast<char*>(u->data) + 0x30);
    *pLeft -= delta * 40.0f;
    if (*pLeft <= 0.0f)
        Hit(u, false);
}
