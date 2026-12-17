#include "D2Assert.h"
#include <emmintrin.h>
struct Anim29A4E0{int index,width;float frame;char pC[0x20];int rate,count,active;};
struct Owner29A4E0{void* p0;Anim29A4E0* animation;char p10[0x10];unsigned char state;};
struct Frame29A4E0{int count,width,unused;};
extern Frame29A4E0 g_00000001419EEAD0[]; // 0x00000001419EEAD0
extern int g_00000001419EEAD4; // 0x00000001419EEAD4
unsigned char sub_00000001402593D0(unsigned char,int); // 0x00000001402593D0
void sub_0000000140299BB0(Anim29A4E0*,int,int); // 0x0000000140299BB0
void sub_0000000140299D60(Anim29A4E0*,int,int); // 0x0000000140299D60
// Non-original minimal animation/owner views; SIMD int conversion models the observed MOVD/CVTDQ2PS scalar publication.
// 0x000000014029A4E0
void sub_000000014029A4E0(unsigned char version,Owner29A4E0* owner){D2_ASSERT(owner);auto initial=owner->animation;initial->count=1;initial->rate=4;auto animation=owner->animation;D2_ASSERT(animation);animation->index=0;animation->frame=0;animation->width=g_00000001419EEAD4;int state=sub_00000001402593D0(version,0);sub_0000000140299BB0(animation,0,state);animation->active=1;auto& frame=g_00000001419EEAD0[animation->index];animation->width=frame.width;union Converted{__m128i bits;__m128 floats;};Converted converted;converted.bits=_mm_cvtsi32_si128(animation->rate*frame.count);converted.floats=_mm_cvtepi32_ps(converted.bits);_mm_store_ss(&animation->frame,converted.floats);sub_0000000140299BB0(animation,0,state);sub_0000000140299D60(animation,0,owner->state);}



