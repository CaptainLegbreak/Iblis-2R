#include "D2Assert.h"
struct Seed_00000001400F5E10{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xE];short level,total;char gap12[2];float current;int elapsed;};
struct sub_0000000140087B30_State;
struct Object140107760{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_00000001400F5E10 seed;char gap30[0x2C];int seqCurrent,seqPrevious;char gap64[0x44];sub_0000000140087B30_State*light;char gapB0[0x74];unsigned flags;char gap128[0x95];unsigned char version;};
struct Record_1400C5F30{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2;char gap88[0x121];unsigned char start,stop;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
void MISSILE_CltDoCommon(Object140107760*,float); // 0x14010EBA0
void*sub_000000014011C0A0(Object140107760*,int); // 0x14011C0A0
// iblis: differs the same object, seen through the types this unit names
void sub_00000001400EE480(void*,Object140107760*,int); // 0x1400EE480
// iblis: differs the same object, seen through the types this unit names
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
inline void Default(Object140107760*u){if(!u)return;auto row=sub_00000001400C5F30(u->version,u->classId);if(row&&row->sound>=0){auto sound=sub_000000014011C0A0(u,row->sound);if(sound)sub_00000001400EE480(sound,u,0);}auto light=ResetLight(u);if(light)sub_0000000140087B30(light);if(u->flags&0x200000)CUNIT_RemoveServerSideUnit(u->id,u->type);else CLIENT_RemoveUnit(u->id,u->type);}
inline int FramesLeft(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}return 0;}
inline int Remaining(Object140107760*u){if(!u||u->type!=3)return 0;Data*d=u->data;if(!d)return 0;return d->total-(int)ceilf(d->current/40.0f);}
inline Data*MissileData(Object140107760*u){if(!u)return nullptr;if(u->type!=3)return nullptr;return u->data;}
inline void SetElapsed(Object140107760*u,int n){Data*d=MissileData(u);if(d)d->elapsed=n;}
int sub_00000001400F5E10(Seed_00000001400F5E10*,int,int); // 0x1400F5E10
Object140107760*MISSILE_SpawnAtRandomUnitInRange(Object140107760*,int,int,int); // 0x1400F7FE0
void MISSILE_InitCltParamMotion(Object140107760*); // 0x1400F8300
inline int Level(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline const int& Max(const int&a,const int&b){return a<b?b:a;}
// Full primary Missile.cpp2772; actual modern floatdelta/elapsed bookkeeping and inclusive RandRange retained. Labelled uint32 arithmetic preserves native overflow bits without C++ signed-overflow assumptions.
// 0x1400F84C0
void sub_00000001400F84C0(Object140107760*u,float delta){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400C5F30(v,(int)id);if(!row||row->sub0<0){Default(u);return;}int missile=row->sub0;if(row->sub1>missile){D2_ASSERT(u);missile=sub_00000001400F5E10(&u->seed,missile,row->sub1);}int level=Level(u);level/=Max(row->p2,1);int count=(int)((unsigned)row->p0+(unsigned)Max(level,2));int difference=(int)((unsigned)row->p1-(unsigned)level);int range=Max(difference,3);auto made=MISSILE_SpawnAtRandomUnitInRange(u,count,range,missile);if(made)MISSILE_InitCltParamMotion(made);SetElapsed(u,Remaining(u));MISSILE_CltDoCommon(u,delta);}
