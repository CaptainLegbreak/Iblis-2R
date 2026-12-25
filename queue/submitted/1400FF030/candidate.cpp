#include "D2Assert.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// non-original: a load that keeps its place, as an atomic load does.
template<class T> __forceinline T Load_1400FF030(const T& value) { const T n = value; _ReadWriteBarrier(); return n; }
struct Seed_00000001400F5E10{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;char gap1C[0x14];int targetX,targetY;};
struct sub_0000000140087B30_State;
struct Path;struct Gfx;
struct Object140107760{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_00000001400F5E10 seed;char gap30[8];Path*path;char gap40[0x1C];int seqCurrent,seqPrevious;char gap64[0x14];Gfx*gfx;char gap80[0x28];sub_0000000140087B30_State*light;char gapB0[0x74];unsigned flags,flagsEx;int extra;char gap130[0x8D];unsigned char version;};
struct Record_1400C5F30{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2;char gap88[0xD5];unsigned char initSteps;char gap15E[0x4B];unsigned char start,stop;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
void MISSILE_CltDoCommon(Object140107760*,float); // 0x14010EBA0
struct Item_14011C0A0;struct Owner_14011C0A0;struct Unit_1400EE480;
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex);   // 0x000000014011C0A0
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
// iblis: differs complete primary CUNIT_RemoveClientSideUnit takes DWORD UnitType; actual retail caller passes MOV EDX,dword unit.type, retaining all32 input bits instead of the registry low-byte view.
extern "C" float ceilf(float); // 0x141518C38
inline sub_0000000140087B30_State* ResetLight(Object140107760*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/light/registry APIs; no downstream bodies reconstructed.
__forceinline void Default(Object140107760*u){if(!u)return;auto row=sub_00000001400C5F30(u->version,u->classId);if(row&&row->sound>=0){auto sound=sub_000000014011C0A0((Unit_1400EE480*)(reinterpret_cast<Owner_14011C0A0*>(u)), row->sound);if(sound)sub_00000001400EE480(sound,reinterpret_cast<Unit_1400EE480*>(u),0);}auto light=ResetLight(u);if(light)sub_0000000140087B30(light);if(u->flags&0x200000)CUNIT_RemoveServerSideUnit(u->id,u->type);else CLIENT_RemoveUnit(u->id,u->type);}
inline int UnitType(Object140107760*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(Object140107760*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(Object140107760*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
inline void SetElapsed(Object140107760*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Path{union{unsigned precisionX;struct{unsigned short fracX,x;};};union{unsigned precisionY;struct{unsigned short fracY,y;};};char gap8[8];union{int staticX;struct{unsigned short targetX,targetY;};};int staticY;char gap18[0x30];unsigned flags;char gap4C[0x24];Object140107760*target;char gap78[8];float direction,newDirection;};
struct Motion{int unused,x,y,z;};struct Gfx{char gap[0x448];Motion*motion;};
struct D2UnitStrc;struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==152,"actual descriptor");
void*MISSILE_CreateClientMissile(D2MissileStrc*,int); // 0x140110210
struct Unit_140067500;struct Unit;
Unit*sub_0000000140067500(Unit_140067500*); // 0x140067500
inline D2UnitStrc*Owner(Object140107760*u){return reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));}
inline int Skill(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(Object140107760*u){if(u&&Load_1400FF030(u->type)==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline int Extra(Object140107760*u){if(!u)return -1;return u->extra;}
__forceinline int X(Object140107760*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Object140107760*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
inline Path*Dynamic(Object140107760*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int Entered(Path*p){if(p)return p->flags&8;return 0;}
inline int*TargetXValue(Object140107760*u){if(!u||u->type!=3||!u->data)return nullptr;return &u->data->targetX;}
inline int*TargetYValue(Object140107760*u){if(!u||u->type!=3||!u->data)return nullptr;return &u->data->targetY;}
inline int TargetX(Object140107760*u){auto p=TargetXValue(u);if(p)return *p;return 0;}
inline int TargetY(Object140107760*u){auto p=TargetYValue(u);if(p)return *p;return 0;}
inline void SetTargetX(Object140107760*u,int n){auto p=TargetXValue(u);if(p)*p=n;}
inline void SetTargetY(Object140107760*u,int n){auto p=TargetYValue(u);if(p)*p=n;}
struct Unit_140237420;
int sub_0000000140237420(Unit_140237420*); // 0x140237420
int sub_00000001402374A0(D2UnitStrc*); // 0x1402374A0
inline float Direction(Path*p){if(!p)return 0;return p->direction;}
inline void SetDirection(Path*p,unsigned char direction){if(p){const unsigned masked=direction&63u;float value=float(masked);p->direction=value;p->newDirection=value;}}
inline void PrecisionX(Object140107760*u,int n){D2_ASSERT(u->type!=5);u->path->precisionX=(unsigned)n;}
inline void PrecisionY(Object140107760*u,int n){D2_ASSERT(u->type!=5);u->path->precisionY=(unsigned)n;}
inline int MotionZ(Object140107760*u){auto g=u->gfx;if(g&&g->motion)return g->motion->z>>11;return 0;}
// Source GfxUtil2159 shifts fixed-point input11 bits; unsigned intermediate defines the same Win64 stored bits for negative values without signed-left-shift UB.
inline void SetMotion(Object140107760*u,int z){const unsigned fixed=(unsigned)z<<11;auto g=u->gfx;if(g&&g->motion){auto m=g->motion;m->x=0;m->y=0;m->z=(int)fixed;}}
// Full primary Missile3417 PathSubMissile. Actual zero-only submissile gate, descriptor152/context/localelapsed stamp, full real GetPath assertions and both sourceinputs preserved.
// 0x1400FF030
void sub_00000001400FF030(Object140107760*u,float delta){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400C5F30(v,(int)id);if(!row||!row->sub0){Default(u);return;}if(Entered(Dynamic(u))){D2MissileStrc p={};p.flags=9;p.owner=Owner(u);p.x=X(u);p.y=Y(u);p.skill=Skill(u);p.level=Level(u);p.castId=Extra(u);p.missile=row->sub0;p.loops=row->p0;MISSILE_CreateClientMissile(&p,0);SetElapsed(u,Remaining(u));}MISSILE_CltDoCommon(u,delta);}
