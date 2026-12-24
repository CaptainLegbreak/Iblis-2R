#include "D2Assert.h"
struct Seed_00000001400F5E10{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xE];short level,total;char gap12[2];float current;int elapsed;};
struct sub_0000000140087B30_State;
struct Object140107760{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_00000001400F5E10 seed;char gap30[0x2C];int seqCurrent,seqPrevious;char gap64[0x44];sub_0000000140087B30_State*light;char gapB0[0x74];unsigned flags;char gap128[0x95];unsigned char version;};
struct Record_1400C5F30{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2;char gap88[0x121];unsigned char start,stop;};
Record_1400C5F30*sub_00000001400C5F30(unsigned char,int); // 0x1400C5F30
void MISSILE_CltDoCommon(Object140107760*,float); // 0x14010EBA0
struct Item_14011C0A0;
struct Owner_14011C0A0;
struct Unit_1400EE480;
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex);   // 0x000000014011C0A0
struct Unit_1400EE480;
void sub_00000001400EE480(void*, Unit_1400EE480*, int); // 0x1400EE480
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
inline void Default(Object140107760*u){if(!u)return;auto row=sub_00000001400C5F30(u->version,u->classId);if(row&&row->sound>=0){auto sound=reinterpret_cast<void*>(sub_000000014011C0A0((Unit_1400EE480*)(reinterpret_cast<Owner_14011C0A0*>(u)), row->sound));if(sound)sub_00000001400EE480(sound,reinterpret_cast<Unit_1400EE480*>(u),0);}auto light=ResetLight(u);if(light)sub_0000000140087B30(light);if(u->flags&0x200000)CUNIT_RemoveServerSideUnit(u->id,u->type);else CLIENT_RemoveUnit(u->id,u->type);}
inline int FramesLeft(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}return 0;}
inline int Remaining(Object140107760*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->total-(int)ceilf(d->current/40.0f);}return 0;}
inline void SetElapsed(Object140107760*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
__forceinline unsigned Random(Seed_00000001400F5E10*s){unsigned long long n=0x6AC690C5ull*s->nLowSeed+s->nHighSeed;s->nHighSeed=(unsigned)(n>>32);s->nLowSeed=(unsigned)n;return (unsigned)n;}
__forceinline unsigned Limited(Seed_00000001400F5E10*s,int max){if(max<=0)return 0;if((max-1)&max)return Random(s)%max;return Random(s)&(max-1);}
inline void SeqFrame(Object140107760*u,int n){D2_ASSERT(u);unsigned bits=(unsigned)n<<8;u->seqCurrent=(int)bits;u->seqPrevious=(int)bits;}
// Full primary Missile.cpp2144; modern dual sequence publication +elapsed update and floatdelta preserved. unsigned shift is labelled bit-pattern view for negative frames.
// 0x1400F6BF0
void sub_00000001400F6BF0(Object140107760*u,float delta){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{id=(unsigned)u->classId;v=u->version;}auto row=sub_00000001400C5F30(v,(int)id);if(!row){Default(u);return;}D2_ASSERT(u);int frame=u->seqCurrent>>8;if(frame==row->start-1){SeqFrame(u,Limited(&u->seed,(int)row->stop-row->start)+frame);}else if(FramesLeft(u)==row->start){int n=row->start-3;SeqFrame(u,n<0?0:n);}else if(FramesLeft(u)<row->start){frame-=2;SeqFrame(u,frame<0?0:frame);}SetElapsed(u,Remaining(u));MISSILE_CltDoCommon(u,delta);}
