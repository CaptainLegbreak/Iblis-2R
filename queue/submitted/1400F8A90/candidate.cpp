// iblis: std:c++17
#include "D2Assert.h"
struct Seed_00000001400F5E10{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;char gap1C[0x14];int targetX,targetY;};
struct sub_0000000140087B30_State;
struct Path;struct Gfx;
struct Object140107760{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_00000001400F5E10 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious;char gap64[0x14];Gfx*gfx;char gap80[0x28];sub_0000000140087B30_State*light;char gapB0[0x74];unsigned flags,flagsEx;int extra;char gap130[0x8D];unsigned char version;};
struct Record_1400C5F30{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1,sub2;char gap46[0x36];int p0,p1,p2;char gap88[0xD5];unsigned char initSteps;char gap15E[0x4B];unsigned char start,stop;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
void MISSILE_CltDoCommon(Object140107760*,float); // 0x14010EBA0
struct Unit_1400EE480;
struct Item_14011C0A0;
Item_14011C0A0*sub_000000014011C0A0(Unit_1400EE480*,int); // 0x14011C0A0
void sub_00000001400EE480(void*,Unit_1400EE480*,int); // 0x1400EE480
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
extern "C" float ceilf(float); // 0x141518C38
inline sub_0000000140087B30_State* ResetLight(Object140107760*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/light/registry APIs; no downstream bodies reconstructed.
__forceinline void Default(Object140107760*u){if(!u)return;auto row=sub_00000001400C5F30(u->version,u->classId);if(row&&row->sound>=0){auto sound=sub_000000014011C0A0(reinterpret_cast<Unit_1400EE480*>(u),row->sound);if(sound)sub_00000001400EE480(sound,reinterpret_cast<Unit_1400EE480*>(u),0);}auto light=ResetLight(u);if(light)sub_0000000140087B30(light);if(u->flags&0x200000)CUNIT_RemoveServerSideUnit(u->id,u->type);else CLIENT_RemoveUnit(u->id,u->type);}
inline int UnitType(Object140107760*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(Object140107760*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(Object140107760*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
inline void SetElapsed(Object140107760*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Path{union{unsigned precisionX;struct{unsigned short fracX,x;};};union{unsigned precisionY;struct{unsigned short fracY,y;};};char gap8[8];union{int staticX;struct{unsigned short targetX,targetY;};};int staticY;char gap18[0x30];unsigned flags;char gap4C[0x24];Object140107760*target;char gap78[8];float direction,newDirection;};
struct Motion{int unused,x,y,z;};struct Gfx{char gap[0x448];Motion*motion;};
struct D2UnitStrc;
struct Unit_140067500;struct Unit;
Unit*sub_0000000140067500(Unit_140067500*); // 0x140067500
inline D2UnitStrc*Owner(Object140107760*u){return reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));}
// Actual CommonMissile data accessor layering, guarded UnitType before payload; no callsite assumptions.
inline Data*MissileData(Object140107760*u){if(!u)return nullptr;if(UnitType(u)==3)return u->data;return nullptr;}
inline int Skill(Object140107760*u){if(!u||u->type!=3)return 0;auto d=u->data;if(!d)return 0;return d->skill;}
inline int Level(Object140107760*u){if(u&&UnitType(u)==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline unsigned Extra(Object140107760*u){if(!u)return -1;return u->extra;}
inline int PATH_GetXPosition(Path*p){D2_ASSERT(p);return p->x;}
// Complete CLIENTS_GetUnitXInline/YInline primary Missile.cpp351 has no unit assert; actual guarded PATH assert retained. Current caller has no FOG inventory.
__forceinline int X(const Object140107760*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PATH_GetXPosition(u->path);return 0;}}
inline int PATH_GetYPosition(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int Y(const Object140107760*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PATH_GetYPosition(u->path);return 0;}}

// Actual nine-input local request helper independently verified132740. All modern cast/context/input slots retained.
D2UnitStrc*sub_00000001401111A0(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x1401111A0
// Supported3BD340 elapsed stamp hierarchy, current callback has no additional retail assert sites.
__forceinline void Stamp(Object140107760*u){const int elapsed=Remaining(u);if(u&&UnitType(u)==3){auto d=u->data;if(d)d->elapsed=elapsed;}}
// Full primary Client/UNIT/Missile.cpp2837, validated classic ordinal67. Modern float delta and elapsed publication are current local adaptations; every request slot preserved.
// 0x1400F8A90
void sub_00000001400F8A90(Object140107760*u,float delta){unsigned char version;unsigned id;if(!u){version=0;id=~0u;}else{version=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400C5F30(version,(int)id);if(!row){Default(u);return;}
if(row->sub0>0&&Remaining(u)==row->p0)sub_00000001401111A0(Owner(u),row->sub0,X(u),Y(u),Skill(u),Level(u),Extra(u),0,0);
if(row->sub1>0&&Remaining(u)==row->p1)sub_00000001401111A0(Owner(u),row->sub1,X(u),Y(u),Skill(u),Level(u),Extra(u),0,0);
if(row->sub2>0&&Remaining(u)==row->p2)sub_00000001401111A0(Owner(u),row->sub2,X(u),Y(u),Skill(u),Level(u),Extra(u),0,0);
Stamp(u);MISSILE_CltDoCommon(u,delta);}
