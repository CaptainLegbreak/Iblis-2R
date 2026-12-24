#include "D2Assert.h"
struct Environment_140252040{int index,width;float frame;char pC[0x20];int rate,count,active;};
struct Owner29A4E0{void* p0;Environment_140252040* animation;char p10[0x10];unsigned char state;};
struct CycleStep_140252040{int count,width,unused;};
extern CycleStep_140252040 g_00000001418FFA60[]; // 0x00000001418FFA60
extern int g_00000001418FFA64; // 0x00000001418FFA64
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x0000000140212520
void sub_0000000140251E90(Environment_140252040*,int,int); // 0x0000000140251E90
void sub_0000000140252040(Environment_140252040*,int,int); // 0x0000000140252040
// Non-original minimal animation/owner views.
// 0x00000001402527C0
void sub_00000001402527C0(unsigned char version,Owner29A4E0* owner){D2_ASSERT(owner);auto initial=owner->animation;initial->count=1;initial->rate=4;auto animation=owner->animation;D2_ASSERT(animation);animation->index=0;animation->frame=0;animation->width=g_00000001418FFA64;int state=DATATBLS_GetActFromLevel(version,0);sub_0000000140251E90(animation,0,state);animation->active=1;auto& frame=g_00000001418FFA60[animation->index];animation->width=frame.width;animation->frame=static_cast<float>(animation->rate*frame.count);sub_0000000140251E90(animation,0,state);sub_0000000140252040(animation,0,owner->state);}



