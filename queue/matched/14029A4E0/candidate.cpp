#include "D2Assert.h"
struct Environment_140299D60{int index,width;float frame;char pC[0x20];int rate,count,active;};
struct Owner29A4E0{void* p0;Environment_140299D60* animation;char p10[0x10];unsigned char state;};
struct CycleStep_140299D60{int count,width,unused;};
extern CycleStep_140299D60 g_00000001419EEAD0[]; // 0x00000001419EEAD0
extern int g_00000001419EEAD4; // 0x00000001419EEAD4
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x00000001402593D0
void sub_0000000140299BB0(Environment_140299D60*,int,int); // 0x0000000140299BB0
void sub_0000000140299D60(Environment_140299D60*,int,int); // 0x0000000140299D60
// Non-original minimal animation/owner views.
// 0x000000014029A4E0
void sub_000000014029A4E0(unsigned char version,Owner29A4E0* owner){D2_ASSERT(owner);auto initial=owner->animation;initial->count=1;initial->rate=4;auto animation=owner->animation;D2_ASSERT(animation);animation->index=0;animation->frame=0;animation->width=g_00000001419EEAD4;int state=DATATBLS_GetActFromLevel(version,0);sub_0000000140299BB0(animation,0,state);animation->active=1;auto& frame=g_00000001419EEAD0[animation->index];animation->width=frame.width;animation->frame=static_cast<float>(animation->rate*frame.count);sub_0000000140299BB0(animation,0,state);sub_0000000140299D60(animation,0,owner->state);}



