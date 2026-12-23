#include "D2Assert.h"
struct Seed_0000000140116E40{unsigned nLowSeed,nHighSeed;};
struct Data{char gap[0xE];short level,total;char gap12[2];float current;int elapsed;};
struct sub_0000000140098180_State;
struct Object140128690{int type,classId,id,mode;Data*data;char gap18[0x10];Seed_0000000140116E40 seed;char gap30[0x2C];int seqCurrent,seqPrevious;char gap64[0x44];sub_0000000140098180_State*light;char gapB0[0x74];unsigned flags;char gap128[0x95];unsigned char version;};
struct Record_1400DD730{char gap[0x32];short sound;char gap34[0xC];short sub0,sub1;char gap44[0x38];int p0,p1,p2;char gap88[0x121];unsigned char start,stop;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
void sub_00000001401300B0(Object140128690*,float); // 0x1401300B0
struct Item_1401414C0;
struct Owner_1401414C0;
struct Unit_14010D840;
Item_1401414C0* sub_00000001401414C0(Unit_14010D840* pOwner, int nIndex);   // 0x00000001401414C0
struct Unit_14010D840;
void sub_000000014010D840(void*, Unit_14010D840*, int); // 0x14010D840
void sub_0000000140098180(sub_0000000140098180_State*); // 0x140098180
void sub_000000014006EEE0(int,int); // 0x14006EEE0
void sub_000000014006EE70(unsigned int, int); // 0x14006EE70
// iblis: differs the type is passed as the whole dword here (mov edx, dword), not a zero-extended byte
extern "C" float ceilf(float); // 0x1415A72F8
inline sub_0000000140098180_State* ResetLight(Object140128690*u){D2_ASSERT(u);auto p=u->light;u->light=nullptr;return p;}
// Full primary Missile.cppCltDoDefault: ordinary opaque local unit sound/light/registry APIs; no downstream bodies reconstructed.
inline void Default(Object140128690*u){if(!u)return;auto row=sub_00000001400DD730(u->version,u->classId);if(row&&row->sound>=0){auto sound=reinterpret_cast<void*>(sub_00000001401414C0((Unit_14010D840*)(reinterpret_cast<Owner_1401414C0*>(u)), row->sound));if(sound)sub_000000014010D840(sound,reinterpret_cast<Unit_14010D840*>(u),0);}auto light=ResetLight(u);if(light)sub_0000000140098180(light);if(u->flags&0x200000)sub_000000014006EEE0(u->id,u->type);else sub_000000014006EE70(u->id,u->type);}
inline int FramesLeft(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return (int)ceilf(d->current/40.0f);}return 0;}
inline int Remaining(Object140128690*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->total-(int)ceilf(d->current/40.0f);}return 0;}
inline void SetElapsed(Object140128690*u,int n){if(u&&u->type==3&&u->data)u->data->elapsed=n;}
__forceinline unsigned Random(Seed_0000000140116E40*s){unsigned long long n=0x6AC690C5ull*s->nLowSeed+s->nHighSeed;s->nHighSeed=(unsigned)(n>>32);s->nLowSeed=(unsigned)n;return (unsigned)n;}
__forceinline unsigned Limited(Seed_0000000140116E40*s,int max){if(max<=0)return 0;if((max-1)&max)return Random(s)%max;return Random(s)&(max-1);}
inline void SeqFrame(Object140128690*u,int n){D2_ASSERT(u);unsigned bits=(unsigned)n<<8;u->seqCurrent=(int)bits;u->seqPrevious=(int)bits;}
// Full primary Missile.cpp2144; modern dual sequence publication +elapsed update and floatdelta preserved. unsigned shift is labelled bit-pattern view for negative frames.
// 0x140117C00
void sub_0000000140117C00(Object140128690*u,float delta){unsigned char v;unsigned id;if(!u){v=0;id=~0u;}else{id=(unsigned)u->classId;v=u->version;}auto row=sub_00000001400DD730(v,(int)id);if(!row){Default(u);return;}D2_ASSERT(u);int frame=u->seqCurrent>>8;if(frame==row->start-1){SeqFrame(u,Limited(&u->seed,(int)row->stop-row->start)+frame);}else if(FramesLeft(u)==row->start){int n=row->start-3;SeqFrame(u,n<0?0:n);}else if(FramesLeft(u)<row->start){frame-=2;SeqFrame(u,frame<0?0:frame);}SetElapsed(u,Remaining(u));sub_00000001401300B0(u,delta);}
