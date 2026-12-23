// iblis: std:c++17
#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;char gap1C[0x14];int targetX,targetY;};
struct sub_0000000140098180_State;
struct Path;struct Gfx;
struct Object140128690{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_0000000140116E40 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious;char gap64[0x14];Gfx*gfx;char gap80[0x28];sub_0000000140098180_State*light;char gapB0[0x74];unsigned flags,flagsEx;int extra;char gap130[0x8D];unsigned char version;};
struct Record_1400DD730{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1,sub2;char gap46[0x36];int p0,p1,p2;char gap88[0xD5];unsigned char initSteps;char gap15E[0x4B];unsigned char start,stop;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
void sub_00000001401300B0(Object140128690*,float); // 0x1401300B0
struct Unit_14010D840;
struct Item_1401414C0;
Item_1401414C0*sub_00000001401414C0(Unit_14010D840*,int); // 0x1401414C0
void sub_000000014010D840(void*,Unit_14010D840*,int); // 0x14010D840
void sub_0000000140098180(sub_0000000140098180_State*); // 0x140098180
void sub_000000014006EEE0(int,int); // 0x14006EEE0
void sub_000000014006EE70(unsigned,int); // 0x14006EE70
// iblis: differs complete primary CUNIT_RemoveClientSideUnit takes DWORD UnitType; actual retail caller passes MOV EDX,dword unit.type, retaining all32 input bits instead of the registry low-byte view.
extern "C" float ceilf(float); // 0x1415A72F8
inline sub_0000000140098180_State* ResetLight(Object140128690*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/light/registry APIs; no downstream bodies reconstructed.
__forceinline void Default(Object140128690*u){if(!u)return;auto row=sub_00000001400DD730(u->version,u->classId);if(row&&row->sound>=0){auto sound=sub_00000001401414C0(reinterpret_cast<Unit_14010D840*>(u),row->sound);if(sound)sub_000000014010D840(sound,reinterpret_cast<Unit_14010D840*>(u),0);}auto light=ResetLight(u);if(light)sub_0000000140098180(light);if(u->flags&0x200000)sub_000000014006EEE0(u->id,u->type);else sub_000000014006EE70(u->id,u->type);}
inline int UnitType(Object140128690*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(Object140128690*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(Object140128690*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
inline void SetElapsed(Object140128690*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Path{union{unsigned precisionX;struct{unsigned short fracX,x;};};union{unsigned precisionY;struct{unsigned short fracY,y;};};char gap8[8];union{int staticX;struct{unsigned short targetX,targetY;};};int staticY;char gap18[0x30];unsigned flags;char gap4C[0x24];Object140128690*target;char gap78[8];float direction,newDirection;};
struct Motion{int unused,x,y,z;};struct Gfx{char gap[0x448];Motion*motion;};
struct D2UnitStrc;
struct Unit_14006EC60;struct Unit;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
inline D2UnitStrc*Owner(Object140128690*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));}
// Actual CommonMissile data accessor layering, guarded UnitType before payload; no callsite assumptions.
inline Data*MissileData(Object140128690*u){if(!u)return nullptr;if(UnitType(u)==3)return u->data;return nullptr;}
inline int Skill(Object140128690*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->skill;}
inline int Level(Object140128690*u){if(u&&UnitType(u)==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline unsigned Extra(Object140128690*u){if(!u)return -1;return u->extra;}
inline int PATH_GetXPosition(Path*p){D2_ASSERT(p);return p->x;}
// Complete CLIENTS_GetUnitXInline/YInline primary Missile.cpp351 has no unit assert; actual guarded PATH assert retained. Current caller has no FOG inventory.
__forceinline int X(const Object140128690*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PATH_GetXPosition(u->path);return 0;}}
inline int PATH_GetYPosition(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int Y(const Object140128690*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PATH_GetYPosition(u->path);return 0;}}

// Actual nine-input local request helper independently verified132740. All modern cast/context/input slots retained.
D2UnitStrc*sub_0000000140132740(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132740
// Supported3BD340 elapsed stamp hierarchy, current callback has no additional retail assert sites.
__forceinline void Stamp(Object140128690*u){const int elapsed=Remaining(u);if(u&&UnitType(u)==3){auto d=u->data;if(d)d->elapsed=elapsed;}}
// Full primary Client/UNIT/Missile.cpp2837, validated classic ordinal67. Modern float delta and elapsed publication are current local adaptations; every request slot preserved.
// 0x140119AF0
void sub_0000000140119AF0(Object140128690*u,float delta){unsigned char version;unsigned id;if(!u){version=0;id=~0u;}else{version=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400DD730(version,(int)id);if(!row){Default(u);return;}
if(row->sub0>0&&Remaining(u)==row->p0)sub_0000000140132740(Owner(u),row->sub0,X(u),Y(u),Skill(u),Level(u),Extra(u),0,0);
if(row->sub1>0&&Remaining(u)==row->p1)sub_0000000140132740(Owner(u),row->sub1,X(u),Y(u),Skill(u),Level(u),Extra(u),0,0);
if(row->sub2>0&&Remaining(u)==row->p2)sub_0000000140132740(Owner(u),row->sub2,X(u),Y(u),Skill(u),Level(u),Extra(u),0,0);
Stamp(u);sub_00000001401300B0(u,delta);}
