#include <emmintrin.h>
// Non-original volatile position view retains the observed read timing across the animation helpers. Non-original inferred animation prefix; private noinline helpers reproduce the fully read native advance/clamp bodies.
struct Animation_8F9000{char pad0[0x88];float delta;volatile float position;float rate,length;int index,count;};
inline float IntegerFloat_8F9000(int value){return _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(value)));}
namespace {
__declspec(noinline)
// 0x0000000140E0AD60
static void sub_0000000140E0AD60(Animation_8F9000* p){float position=p->position;float length=p->length;int old=p->index;int count=p->count;int whole=_mm_cvtt_ss2si(_mm_set_ss(position/length));int index=(int)((unsigned int)whole+(unsigned int)old);if(position<0.0f)index=(int)((unsigned int)index-1);int bounded=index;if(count){if(index<0)bounded=0;else if(index>=count)bounded=(int)((unsigned int)count-1);}int difference=(int)((unsigned int)bounded-(unsigned int)old);if(difference){p->index=bounded;p->position=position-IntegerFloat_8F9000(difference)*length;}}
__declspec(noinline)
// 0x0000000140E0B020
static float sub_0000000140E0B020(Animation_8F9000* p){float delta=p->delta;if(delta==0.0f)return p->position;float position=delta*p->rate+p->position;p->position=position;if(position<0.0f){if(!p->count||p->index>0)sub_0000000140E0AD60(p);}else if(position>=p->length){if(!p->count||p->index<p->count-1)sub_0000000140E0AD60(p);}float result=p->position;p->delta=0.0f;return result;}
}
struct Owner_8F9000{void* unknown;Animation_8F9000* animation;};
// Returns remaining time for finite forward/reverse animation, or the observed unbounded sentinel.
// 0x00000001408F9000
float sub_00000001408F9000(Owner_8F9000* owner){Animation_8F9000* p=owner->animation;if(!p)return 0.0f;float position=sub_0000000140E0B020(p);if(p->count){float rate=p->rate;if(rate>0.0f){int index=p->index;if(index>=p->count)return 0.0f;float length=p->length;float cycle=length/rate;float current=(length-position)/rate;int remaining=(int)((unsigned int)p->count-(unsigned int)index-1);return IntegerFloat_8F9000(remaining)*cycle+current;}if(rate<0.0f){int index=p->index;if(index<0)return 0.0f;return position/(-rate)-(p->length/rate)*IntegerFloat_8F9000(index);}}return 1.914088111106183e38f;}




