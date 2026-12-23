#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xE];short level,total;char gap12[2];float current;int elapsed;};
struct sub_0000000140098180_State;
struct Object140128690{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_0000000140116E40 seed;char gap30[0x2C];int seqCurrent,seqPrevious;char gap64[0x44];sub_0000000140098180_State*light;char gapB0[0x74];unsigned flags;char gap128[0x95];unsigned char version;};
struct Record_1400DD730{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2;char gap88[0x121];unsigned char start,stop;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
void sub_00000001401300B0(Object140128690*,float); // 0x1401300B0
void*sub_00000001401414C0(Object140128690*,int); // 0x1401414C0
// iblis: differs the same object, seen through the types this unit names
void sub_000000014010D840(void*,Object140128690*,int); // 0x14010D840
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140098180(sub_0000000140098180_State*); // 0x140098180
void sub_000000014006EEE0(int,int); // 0x14006EEE0
void sub_000000014006EE70(int,int); // 0x14006EE70
// iblis: differs the same object, seen through the types this unit names
extern "C" float ceilf(float); // 0x1415A72F8
inline sub_0000000140098180_State* ResetLight(Object140128690*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/light/registry APIs; no downstream bodies reconstructed.
inline void Default(Object140128690*u){if(!u)return;auto row=sub_00000001400DD730(u->version,u->classId);if(row&&row->sound>=0){auto sound=sub_00000001401414C0(u,row->sound);if(sound)sub_000000014010D840(sound,u,0);}auto light=ResetLight(u);if(light)sub_0000000140098180(light);if(u->flags&0x200000)sub_000000014006EEE0(u->id,u->type);else sub_000000014006EE70(u->id,u->type);}
inline int FramesLeft(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}return 0;}
inline int Remaining(Object140128690*u){if(!u||u->type!=3)return 0;Data*d=u->data;if(!d)return 0;return d->total-(int)ceilf(d->current/40.0f);}
inline Data*MissileData(Object140128690*u){if(!u)return nullptr;if(u->type!=3)return nullptr;return u->data;}
inline void SetElapsed(Object140128690*u,int n){Data*d=MissileData(u);if(d)d->elapsed=n;}
int sub_0000000140116E40(Seed_0000000140116E40*,int,int); // 0x140116E40
Object140128690*sub_0000000140119010(Object140128690*,int,int,int); // 0x140119010
void sub_0000000140119330(Object140128690*); // 0x140119330
inline int Level(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline const int& Max(const int&a,const int&b){return a<b?b:a;}
// Full primary Missile.cpp2772; actual modern floatdelta/elapsed bookkeeping and inclusive RandRange retained. Labelled uint32 arithmetic preserves native overflow bits without C++ signed-overflow assumptions.
// 0x1401194D0
void sub_00000001401194D0(Object140128690*u,float delta){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{v=u->version;id=(unsigned)u->classId;}auto row=sub_00000001400DD730(v,(int)id);if(!row||row->sub0<0){Default(u);return;}int missile=row->sub0;if(row->sub1>missile){D2_ASSERT(u);missile=sub_0000000140116E40(&u->seed,missile,row->sub1);}int level=Level(u);level/=Max(row->p2,1);int count=(int)((unsigned)row->p0+(unsigned)Max(level,2));int difference=(int)((unsigned)row->p1-(unsigned)level);int range=Max(difference,3);auto made=sub_0000000140119010(u,count,range,missile);if(made)sub_0000000140119330(made);SetElapsed(u,Remaining(u));sub_00000001401300B0(u,delta);}
