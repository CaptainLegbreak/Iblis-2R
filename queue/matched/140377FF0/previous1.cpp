#include "D2Assert.h"
struct Unit;struct Object_14027F740;struct Info_14027F740{void*data;int frames,height;};struct AnimData{char a[8];int frames;};
struct FramePair{unsigned first,second;};
struct Unit{int type,cls,id,mode;char a10[0x28];void*path;void*sequence;char a48[0x14];FramePair sequenceFrames;int frameCount;char a68[2];unsigned char action;char a6B[5];AnimData*animData;};
void sub_000000014027EFA0(Unit*,int,int,int); // 0x000000014027EFA0
void sub_000000014027F740(Object_14027F740*); // 0x000000014027F740
Info_14027F740*sub_00000001402D4C60(Object_14027F740*); // 0x00000001402D4C60
void sub_000000014027FE50(Unit*,const char*,int); // 0x000000014027FE50
extern const char g_00000001415F6C40[]; // 0x00000001415F6C40
// Current retail file/line arguments are the observed shared constant and0; no callee implementation or omission.
inline void*SequenceData(Unit*u){auto p=sub_00000001402D4C60(reinterpret_cast<Object_14027F740*>(u));return p?p->data:nullptr;}
inline void*Path(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
// Full primary SUnit.cpp502 SUNIT_InitializeAnimation, exact3832B0 independently identifies role. Local modern sequence-frame reset is an explicit same8-byte two-DWORD value view, not a claim of recovered scalar frame type.
// 0x0000000140377FF0
void sub_0000000140377FF0(Unit*u){D2_ASSERT(u);u->action=0;int playerSequence=0;if(u->type==0&&u->mode==18)playerSequence=1;if(((u->type==1&&u->mode==14)||playerSequence)&&SequenceData(u)){sub_000000014027F740(reinterpret_cast<Object_14027F740*>(u));sub_000000014027FE50(u,g_00000001415F6C40,0);return;}u->sequence=nullptr;u->sequenceFrames.first=0;u->sequenceFrames.second=0;if(Path(u))sub_000000014027FE50(u,g_00000001415F6C40,0);else sub_000000014027EFA0(u,u->type,u->cls,u->mode);u->frameCount=u->animData->frames<<8;}
