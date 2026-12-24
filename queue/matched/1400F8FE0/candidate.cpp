#include "D2Assert.h"
struct Seed_00000001400F5E10{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xC];short skill,level,total;char gap12[2];float current;int elapsed;};
struct sub_0000000140087B30_State;
struct Object140107760{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_00000001400F5E10 seed;char gap30[0x2C];int seqCurrent,seqPrevious;char gap64[0x44];sub_0000000140087B30_State*light;char gapB0[0x74];unsigned flags;char gap128[0x95];unsigned char version;};
struct Record_1400C5F30{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2;char gap88[0x121];unsigned char start,stop;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
void MISSILE_CltDoCommon(Object140107760*,float); // 0x14010EBA0
struct Unit_1400EE480;
struct Item_14011C0A0;
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex);   // 0x000000014011C0A0
void sub_00000001400EE480(void* pKey, Unit_1400EE480* pUnit, int bForce);   // 0x00000001400EE480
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
__forceinline void Default(Object140107760*u){if(!u)return;auto row=sub_00000001400C5F30(u->version,u->classId);if(row&&row->sound>=0){auto sound=((void*)sub_000000014011C0A0(reinterpret_cast<Unit_1400EE480*>(u), row->sound));if(sound)sub_00000001400EE480(sound, reinterpret_cast<Unit_1400EE480*>(u), 0);}auto light=ResetLight(u);if(light)sub_0000000140087B30(light);if(u->flags&0x200000)CUNIT_RemoveServerSideUnit(u->id,u->type);else CLIENT_RemoveUnit(u->id,u->type);}
inline int UnitType(Object140107760*u){if(!u)return 6;return u->type;}
// Complete supported93847 1403BB0F0/1403BB1E0 frame helper layering; old file/line debug diagnostics are absent from these retail caller sites; actual current FOG asserts unchanged.
__forceinline int FramesLeft(Object140107760*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}
__forceinline int Remaining(Object140107760*u){if(!u||UnitType(u)!=3)return 0;auto d=u->data;if(!d)return 0;int remaining=FramesLeft(u);return d->total-remaining;}
inline void SetElapsed(Object140107760*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
struct Record_1401B7560{char gap[0x190];int calc0,calc1;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
struct Unit_140067500;
struct Unit;
Unit*sub_0000000140067500(Unit_140067500*); // 0x140067500
struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
int sub_00000001400F5E10(Seed_00000001400F5E10*,int,int); // 0x1400F5E10
Object140107760*MISSILE_SpawnAtRandomUnitInRange(Object140107760*,int,int,int); // 0x1400F7FE0
void MISSILE_InitCltParamMotion(Object140107760*); // 0x1400F8300
inline int Skill(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
// Complete primary Client/UNIT/Missile.cpp4204, all modern dataset/formula/floatdelta slots retained. No networking implementation; source-known local spawn/update APIs opaque.
// 0x1400F8FE0
void sub_00000001400F8FE0(Object140107760*u,float delta){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}struct {int value;int level;Object_1401B5340*owner;int range;} local;auto row=sub_00000001400C5F30(v,(int)id);if(!row||row->sub0<0){Default(u);return;}local.range=row->sub0;if(row->sub1>local.range){D2_ASSERT(u);local.range=sub_00000001400F5E10(&u->seed,local.range,row->sub1);}int skill=Skill(u);auto skillRow=sub_0000000140067390(v,skill);if(!skillRow){Default(u);return;}local.owner=reinterpret_cast<Object_1401B5340*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));local.level=Level(u);local.value=sub_000000014028D240(v,local.owner,skillRow->calc0,skill,local.level);int b=sub_000000014028D240(v,local.owner,skillRow->calc1,skill,local.level);if(b&&local.value>0){auto made=MISSILE_SpawnAtRandomUnitInRange(u,local.value,b,local.range);if(made)MISSILE_InitCltParamMotion(made);SetElapsed(u,Remaining(u));MISSILE_CltDoCommon(u,delta);return;}Default(u);}
